#!/usr/bin/env python3
"""
editor_submit.py - stage a Codeforces submission in the VS Code integrated browser.

Run it on the VPS from a VS Code Remote-SSH session (a terminal or an agent of that window).

  stage   puts the source file on the clipboard of the machine VS Code runs on and opens the
          contest's submit page in an integrated-browser tab of this window.
  watch   waits until a new submission of HANDLE shows up in the public API and prints its score.

It never passes the "Verify you are human" check and never clicks Submit. In the opened tab you
click into the source box, press Ctrl+V, pass the check and click Submit.

How it reaches the editor: VS Code has no command line for its browser, so `stage` builds a
one-shot helper extension, installs it through the remote `code` CLI (it runs once, right away),
waits for its report and uninstalls it again.

    python3 editor_submit.py stage                      # ../../solution.cpp, contest 2291
    python3 editor_submit.py stage --file other.cpp --handle HANDLE
    python3 editor_submit.py watch HANDLE --after 401834581 --minutes 30
"""
import argparse
import glob
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_FILE = os.path.normpath(os.path.join(HERE, '..', '..', 'solution.cpp'))
PUBLISHER, NAME = 'local-helper', 'cf-editor-submit'

EXTENSION_JS = r"""
const vscode = require('vscode');
const fs = require('fs');
const path = require('path');

async function activate() {
  let req;
  try { req = JSON.parse(fs.readFileSync(path.join(__dirname, 'request.json'), 'utf8')); } catch (e) { return; }
  if (Date.now() > req.expires || fs.existsSync(req.resultFile)) return;   // one-shot
  const out = { url: req.url, started: new Date().toISOString() };
  const write = () => { try { fs.writeFileSync(req.resultFile, JSON.stringify(out, null, 1)); } catch (e) {} };
  write();
  try {
    if (req.clipboardFile) {
      const text = fs.readFileSync(req.clipboardFile, 'utf8');
      await vscode.env.clipboard.writeText(text);
      const back = await vscode.env.clipboard.readText();
      const norm = s => s.replace(/\r\n/g, '\n');
      out.clipboard = { chars: text.length, verified: norm(back) === norm(text) };
      write();
    }
    if (req.url) {
      const all = await vscode.commands.getCommands(true);
      if (!all.includes('workbench.action.browser.open')) throw new Error('this VS Code has no integrated browser');
      const count = () => vscode.window.tabGroups.all.reduce((n, g) => n + g.tabs.length, 0);
      out.tabsBefore = count();
      await vscode.commands.executeCommand('workbench.action.browser.open', req.url);
      await new Promise(r => setTimeout(r, req.settleMs));
      out.tabsAfter = count();
      const at = vscode.window.tabGroups.activeTabGroup.activeTab;
      out.activeTab = at ? at.label : null;
    }
    out.ok = true;
  } catch (e) {
    out.ok = false;
    out.error = String((e && e.stack) || e);
  }
  out.finished = new Date().toISOString();
  write();
}
exports.activate = activate;
exports.deactivate = () => {};
"""

VSIXMANIFEST = """<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011">
  <Metadata>
    <Identity Language="en-US" Id="%(name)s" Version="%(version)s" Publisher="%(publisher)s"/>
    <DisplayName>Codeforces submit staging (one-shot helper)</DisplayName>
    <Description xml:space="preserve">Opens one page in the integrated browser and fills the clipboard, once. Safe to uninstall.</Description>
    <Tags></Tags>
    <Categories>Other</Categories>
    <GalleryFlags>Public</GalleryFlags>
    <Properties>
      <Property Id="Microsoft.VisualStudio.Code.Engine" Value="^1.90.0"/>
      <Property Id="Microsoft.VisualStudio.Code.ExtensionKind" Value="workspace"/>
    </Properties>
  </Metadata>
  <Installation><InstallationTarget Id="Microsoft.VisualStudio.Code"/></Installation>
  <Dependencies/>
  <Assets><Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true"/></Assets>
</PackageManifest>
"""

CONTENT_TYPES = ('<?xml version="1.0" encoding="utf-8"?>\n'
                 '<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">'
                 '<Default Extension=".json" ContentType="application/json"/>'
                 '<Default Extension=".js" ContentType="application/javascript"/>'
                 '<Default Extension=".vsixmanifest" ContentType="text/xml"/></Types>\n')


def code_cli():
    """The remote `code` CLI and the environment that points it at a live editor window."""
    exe = shutil.which('code')
    if not exe or 'remote-cli' not in os.path.realpath(exe):
        found = sorted(glob.glob(os.path.expanduser('~/.vscode-server/cli/servers/*/server/bin/remote-cli/code')),
                       key=os.path.getmtime)
        if not found:
            sys.exit('no VS Code remote CLI found: run this inside a VS Code Remote-SSH session')
        exe = found[-1]
    socks = []
    cur = os.environ.get('VSCODE_IPC_HOOK_CLI')
    if cur and os.path.exists(cur):
        socks.append(cur)                       # the window this process was started from
    else:
        socks += sorted(glob.glob('/run/user/%d/vscode-ipc-*.sock' % os.getuid()), key=os.path.getmtime, reverse=True)
    if not socks:
        sys.exit('no VS Code window socket found (VSCODE_IPC_HOOK_CLI)')
    return exe, socks


def run_code(exe, sock, args, timeout=90):
    env = dict(os.environ, VSCODE_IPC_HOOK_CLI=sock)
    try:
        r = subprocess.run([exe] + args, env=env, capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return 124, 'timed out'
    return r.returncode, (r.stdout + r.stderr).strip()


def fetch(contest, handle):
    r = subprocess.run(['curl', '-s', '-m', '30', '-A', 'cf-client',
                        'https://codeforces.com/api/contest.status?contestId=%d&handle=%s' % (contest, handle)],
                       capture_output=True, text=True)
    try:
        d = json.loads(r.stdout)
    except ValueError:
        return None
    return d.get('result') if d.get('status') == 'OK' else None


def last_id(contest, handle):
    subs = fetch(contest, handle)
    return max((s['id'] for s in subs), default=0) if subs is not None else None


def stage(a):
    src = os.path.abspath(a.file)
    if not a.no_clipboard and not os.path.isfile(src):
        sys.exit('source file not found: ' + src)
    if a.handle:
        print('last submission id before staging:', last_id(a.contest, a.handle))
    url = a.url or 'https://codeforces.com/contest/%d/submit' % a.contest
    work = tempfile.mkdtemp(prefix='cf-editor-submit-')
    result = os.path.join(work, 'result.json')
    now = time.time()
    version = '1.%d.%d' % (int(time.strftime('%y%m%d', time.gmtime(now))), int(now) % 86400 + 1)   # new every run
    package = {'name': NAME, 'publisher': PUBLISHER, 'version': version,
               'displayName': 'Codeforces submit staging (one-shot helper)',
               'description': 'Opens one page in the integrated browser and fills the clipboard, once. Safe to uninstall.',
               'engines': {'vscode': '^1.90.0'}, 'extensionKind': ['workspace'],
               'activationEvents': ['onStartupFinished'], 'main': './extension.js'}
    request = {'url': url, 'clipboardFile': None if a.no_clipboard else src, 'resultFile': result,
               'settleMs': 5000, 'expires': int((now + 120) * 1000)}
    vsix = os.path.join(work, 'helper.vsix')
    with zipfile.ZipFile(vsix, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('extension.vsixmanifest', VSIXMANIFEST % {'name': NAME, 'version': version, 'publisher': PUBLISHER})
        z.writestr('[Content_Types].xml', CONTENT_TYPES)
        z.writestr('extension/package.json', json.dumps(package, indent=1))
        z.writestr('extension/extension.js', EXTENSION_JS)
        z.writestr('extension/request.json', json.dumps(request, indent=1))

    exe, socks = code_cli()
    used = None
    for sock in socks:
        rc, text = run_code(exe, sock, ['--install-extension', vsix])
        if rc == 0 and 'successfully installed' in text:
            used = sock
            break
    if not used:
        sys.exit('could not install the helper into a VS Code window:\n' + text)

    out = None
    end = time.time() + 40
    while time.time() < end:
        try:
            with open(result) as f:
                out = json.load(f)
            if 'finished' in out:
                break
        except (OSError, ValueError):
            pass
        time.sleep(0.5)

    rc, text = run_code(exe, used, ['--uninstall-extension', '%s.%s' % (PUBLISHER, NAME)])
    if rc != 0 or 'successfully uninstalled' not in text:
        print('warning: helper extension was not uninstalled (%s); remove "%s.%s" in the Extensions view'
              % (text.splitlines()[-1] if text else rc, PUBLISHER, NAME))
    else:
        shutil.rmtree(work, ignore_errors=True)

    if not out or 'finished' not in out:
        sys.exit('the helper did not report back (not activated in this window?): %s' % out)
    if not out.get('ok'):
        sys.exit('helper failed: %s' % out.get('error'))
    clip = out.get('clipboard')
    if clip:
        print('clipboard: %s, %d chars, %s' % (os.path.basename(src), clip['chars'],
                                               'verified' if clip['verified'] else 'NOT verified by read-back'))
    opened = out.get('tabsAfter', 0) > out.get('tabsBefore', 0)
    print('browser tab: %s (active tab: %s)' % ('opened' if opened else 'no new tab counted', out.get('activeTab')))
    print('page: ' + url)
    return 0 if opened and (not clip or clip['verified']) else 2


def watch(a):
    floor = a.after if a.after is not None else last_id(a.contest, a.handle)
    if floor is None:
        sys.exit('API not reachable')
    end = time.time() + 60 * a.minutes
    seen = False
    while time.time() < end:
        time.sleep(a.interval)
        subs = fetch(a.contest, a.handle)
        new = sorted((s for s in subs or [] if s['id'] > floor), key=lambda s: s['id'])
        if not new:
            continue
        s = new[0]
        if s.get('verdict') in (None, 'TESTING'):
            if not seen:
                print('submission %d received, being judged' % s['id'], flush=True)
                seen = True
            continue
        print('submission %d: %s, %s points, %s ms, %d MB' % (
            s['id'], s.get('verdict'), s.get('points'), s.get('timeConsumedMillis'),
            s.get('memoryConsumedBytes', 0) // (1 << 20)))
        return 0
    print('no new submission after %d within %d min' % (floor, a.minutes))
    return 3


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('stage', help='clipboard + open the submit page in the editor browser')
    s.add_argument('--file', default=DEFAULT_FILE)
    s.add_argument('--contest', type=int, default=2291)
    s.add_argument('--url', help='page to open (default: the contest submit page)')
    s.add_argument('--no-clipboard', action='store_true', help='only open the page')
    s.add_argument('--handle', help='also print the latest submission id of this handle (for watch --after)')
    w = sub.add_parser('watch', help='wait for the next submission in the API')
    w.add_argument('handle')
    w.add_argument('--contest', type=int, default=2291)
    w.add_argument('--after', type=int, help='only submissions with a larger id count')
    w.add_argument('--minutes', type=int, default=30)
    w.add_argument('--interval', type=int, default=20)
    a = p.parse_args()
    return stage(a) if a.cmd == 'stage' else watch(a)


if __name__ == '__main__':
    sys.exit(main())

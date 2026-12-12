#!/usr/bin/env python3
"""
cf_submit.py - fill the Codeforces submit form from a source file, then hand the
browser back to you for the "Verify you are human" check and the final Submit click.

It NEVER clicks Submit and NEVER touches the captcha. Those stay with you, on purpose:
Codeforces puts the Cloudflare human-check on the submit flow to keep bots out.
This tool only removes the hand-pasting: it picks the language and attaches the
current source, then waits.

Runs on the machine whose browser holds your Codeforces login (e.g. your Windows
box), because the captcha needs a window you can see and click.

Usage (one-off):
    python cf_submit.py --file solution.cpp

Usage (watch: re-fill every time the file changes; you still click Submit each time):
    python cf_submit.py --file solution.cpp --watch

If you edit on a remote VPS, pull the latest before each fill:
    python cf_submit.py --file ./solution.cpp --watch \
        --pull-cmd "scp -q root@YOUR_VPS_HOST:/cf2026/cf2291a/solution.cpp ./solution.cpp"

First run: a Chromium window opens using a persistent profile in ./cf-profile.
Log in to Codeforces once; the login is remembered for later runs.

Setup:
    pip install playwright
    playwright install chromium
"""
import argparse
import hashlib
import os
import subprocess
import sys
import time

try:
    from playwright.sync_api import sync_playwright
except ImportError:
    sys.exit("Playwright is not installed. Run:\n  pip install playwright\n  playwright install chromium")

PROBLEM_SELECTORS = ['select[name="submittedProblemIndex"]']
LANG_SELECTORS = ['select[name="programTypeId"]']
FILE_SELECTORS = ['input[name="sourceFile"]']


def file_hash(path):
    try:
        with open(path, "rb") as f:
            return hashlib.sha256(f.read()).hexdigest()
    except OSError:
        return None


def pull(pull_cmd):
    if not pull_cmd:
        return
    try:
        subprocess.run(pull_cmd, shell=True, check=True)
    except subprocess.CalledProcessError as e:
        print(f"  ! pull-cmd failed ({e.returncode}); using the local copy as-is")


def first_matching(page, selectors):
    for sel in selectors:
        loc = page.locator(sel)
        try:
            if loc.count() > 0:
                return loc.first
        except Exception:
            continue
    return None


def fill_form(page, args, abspath):
    url = f"https://codeforces.com/contest/{args.contest}/submit"
    page.goto(url, wait_until="domcontentloaded")

    if "/enter" in page.url or "login" in page.url.lower():
        print("  You are not logged in. Log in to Codeforces in this window, then save again.")
        return False

    prob = first_matching(page, PROBLEM_SELECTORS)
    if prob is not None:
        picked = False
        for how in (dict(value=args.problem), dict(label=args.problem)):
            try:
                prob.select_option(**how)
                picked = True
                break
            except Exception:
                continue
        if not picked:
            try:
                opts = prob.locator("option").all_inner_texts()
                match = next((o for o in opts if o.strip().startswith(args.problem)), None)
                if match:
                    prob.select_option(label=match)
                    picked = True
            except Exception:
                pass
        if not picked:
            print(f"  ! could not select problem {args.problem}; pick it by hand")

    lang = first_matching(page, LANG_SELECTORS)
    if lang is not None:
        picked = False
        for how in (dict(label=args.lang), dict(value=args.lang)):
            try:
                lang.select_option(**how)
                picked = True
                break
            except Exception:
                continue
        if not picked:
            # fall back: match any option whose text contains the key phrase
            try:
                opts = lang.locator("option").all_inner_texts()
                match = next((o for o in opts if args.lang_contains.lower() in o.lower()), None)
                if match:
                    lang.select_option(label=match)
                    picked = True
            except Exception:
                pass
        if not picked:
            print(f"  ! could not select language '{args.lang}'; pick it by hand")

    finput = first_matching(page, FILE_SELECTORS)
    if finput is None:
        print("  ! could not find the file input; paste the code by hand")
        return False
    finput.set_input_files(abspath)
    print("  Form ready: language set, source attached.")
    print("  >>> Do the 'Verify you are human' check and click Submit. <<<")
    return True


def main():
    ap = argparse.ArgumentParser(description="Fill the Codeforces submit form; you do the captcha + Submit.")
    ap.add_argument("--file", required=True, help="path to the source file to submit")
    ap.add_argument("--contest", default="2291")
    ap.add_argument("--problem", default="A")
    ap.add_argument("--lang", default="GNU G++23 14.2 (64 bit, msys2)",
                    help="exact language label as shown in the dropdown")
    ap.add_argument("--lang-contains", default="G++23",
                    help="fallback substring to match the language if the exact label changes")
    ap.add_argument("--watch", action="store_true", help="re-fill every time the file changes")
    ap.add_argument("--pull-cmd", default="", help="shell command run before each fill (e.g. scp from the VPS)")
    ap.add_argument("--profile-dir", default="cf-profile", help="persistent browser profile dir")
    args = ap.parse_args()

    with sync_playwright() as pw:
        ctx = pw.chromium.launch_persistent_context(
            args.profile_dir, headless=False, args=["--start-maximized"],
            viewport=None,
        )
        page = ctx.pages[0] if ctx.pages else ctx.new_page()

        def do_fill():
            pull(args.pull_cmd)
            abspath = os.path.abspath(args.file)
            if not os.path.exists(abspath):
                print(f"  ! {abspath} does not exist")
                return
            print(f"[{time.strftime('%H:%M:%S')}] filling from {abspath}")
            fill_form(page, args, abspath)

        do_fill()

        if not args.watch:
            input("Press Enter here when you are done to close the browser... ")
            ctx.close()
            return

        print("\nWatching for changes. Edit + save solution.cpp; each save re-fills the form.")
        print("You still pass the captcha and click Submit each time. Ctrl+C to stop.\n")
        last = file_hash(os.path.abspath(args.file))
        try:
            while True:
                time.sleep(1.5)
                if args.pull_cmd:
                    pull(args.pull_cmd)
                h = file_hash(os.path.abspath(args.file))
                if h and h != last:
                    last = h
                    print(f"[{time.strftime('%H:%M:%S')}] change detected")
                    fill_form(page, args, os.path.abspath(args.file))
        except KeyboardInterrupt:
            print("\nStopped.")
        finally:
            ctx.close()


if __name__ == "__main__":
    main()

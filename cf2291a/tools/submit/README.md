# editor_submit — stage a submission in the VS Code browser tab (runs on the VPS)

```
python3 editor_submit.py stage --handle HANDLE     # ../../solution.cpp -> clipboard, submit page -> editor browser tab
python3 editor_submit.py watch HANDLE --after ID   # wait for the next submission in the API, print its score
```

`stage` puts the source on the clipboard of the machine VS Code runs on and opens
`https://codeforces.com/contest/2291/submit` in an integrated-browser tab of the current
Remote-SSH window (it installs a one-shot helper extension, lets it run once, uninstalls it).
You click into the source box, press Ctrl+V, pass the human check and click **Submit**.
Like `cf_submit.py` below, it never clicks Submit and never touches the captcha.

# cf_submit — paste-free Codeforces submitting

Fills the Codeforces submit form from your source file and then **stops**: you pass the
"Verify you are human" check and click **Submit** yourself.

It never clicks Submit and never touches the captcha — those are there to keep bots out of
the submit flow, and automating them risks your account. This tool only kills the hand-pasting.

Run it on the machine whose browser has your Codeforces login (your Windows box), because the
captcha needs a window you can see and click. A headless server can't show you the captcha.

## Setup (once, on Windows)

```
pip install playwright
playwright install chromium
```

## Use

One submission, from a local file:

```
python cf_submit.py --file solution.cpp
```

Watch mode — re-fills the form every time the file changes (you still click Submit each time):

```
python cf_submit.py --file solution.cpp --watch
```

You edit `solution.cpp` on the Linux VPS — pull the latest before each fill:

```
python cf_submit.py --file ./solution.cpp --watch ^
  --pull-cmd "scp -q root@YOUR_VPS_HOST:/cf2026/cf2291a/solution.cpp ./solution.cpp"
```

First run opens a Chromium window on a saved profile (`./cf-profile`). Log in to Codeforces
once; later runs stay logged in.

## Options

- `--file` source file to submit (required)
- `--contest` default `2291`
- `--problem` default `A`
- `--lang` exact language label, default `GNU G++23 14.2 (64 bit, msys2)`
- `--lang-contains` fallback substring if the label changes, default `G++23`
- `--watch` re-fill on every change
- `--pull-cmd` shell command run before each fill (e.g. the scp above)
- `--profile-dir` browser profile dir, default `cf-profile`

## What it does not do

- No captcha solving or bypass.
- No clicking Submit.
- No login automation (you log in once, by hand, in the saved profile).

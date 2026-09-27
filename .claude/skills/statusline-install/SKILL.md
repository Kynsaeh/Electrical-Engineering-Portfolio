---
name: statusline-install
description: Install this portfolio's Claude Code statusline (model, gradient-colored token count, context %) on this machine.
disable-model-invocation: true
---

Installs the statusline bundled beside this file (`statusline.sh`):

`[Model] | tokens: 112,345 | 42% context`

The token count shifts in a smooth gradient: solid green up to 75k, fading to yellow at 100k, orange at 125k, and red at 150k and above. It uses 24-bit color, which Windows Terminal, iTerm2, and most modern terminals support.

`preview.png` beside this file shows the gradient and the statusline at sample token counts; show it to the user before installing.

This changes the user's global Claude Code setup (`~/.claude/`), so show and confirm each step that overwrites something before doing it.

## 1. Check prerequisites

- **bash**: on Windows this means Git Bash (`bash --version`). macOS and Linux have it.
- **jq**: `jq --version`. If missing, offer the install command for the OS and run it only after the user agrees: Windows `winget install jqlang.jq` · macOS `brew install jq` · Debian/Ubuntu `sudo apt install jq`.

Done when both print a version in a new shell.

## 2. Install the script

- If `~/.claude/statusline.sh` exists and differs from the bundled one, show the diff and back it up to `~/.claude/statusline.sh.bak` before replacing it.
- Copy the bundled `statusline.sh` to `~/.claude/statusline.sh`.

## 3. Point Claude Code at it

Read `~/.claude/settings.json` (create `{}` if absent) and set only the `statusLine` key, leaving every other setting as it was:

```json
"statusLine": { "type": "command", "command": "bash ~/.claude/statusline.sh" }
```

If a different `statusLine` is already set, show it and ask before replacing it.

## 4. Verify

```
echo '{"model":{"display_name":"Test"},"context_window":{"used_percentage":42,"total_input_tokens":112345}}' | bash ~/.claude/statusline.sh
```

Done when it prints `[Test] | tokens: 112,345 | 42% context` with the token count in orange-yellow. Tell the user the statusline appears on the next Claude Code session.

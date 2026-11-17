---
name: auto-handoff
description: Turn the automatic session handoff on or off, or show its state.
argument-hint: "on | off | status"
disable-model-invocation: true
---

The automatic handoff is a Stop hook (`.claude/hooks/auto-handoff.js`, registered in `.claude/settings.json`). After each reply it checks how much context the session uses. Once that passes 150,000 tokens, it asks Claude to run the `portfolio-handoff` skill, once per session. Typing `/portfolio-handoff` by hand works whether this is on or off.

Each person's switch is the file `.claude/auto-handoff.local`, which git ignores. It holds one word, `on` or `off`. No file means off.

The argument is: `$ARGUMENTS`

- `on`: write `on` to `.claude/auto-handoff.local` (create it if missing). Tell the user it is on from the next reply onward.
- `off`: write `off` to `.claude/auto-handoff.local`. Tell the user it is off.
- `status`, or no argument: read `.claude/auto-handoff.local` and report on or off (missing file = off), plus the 150,000-token threshold. Change nothing.
- Anything else: say the choices are `on`, `off` and `status`, and change nothing.

Change only that file. The hook needs Node.js on PATH; if `node --version` fails, tell the user the hook can't run on this machine.

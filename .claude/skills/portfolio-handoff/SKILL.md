---
name: portfolio-handoff
description: Write a session handoff for this portfolio so a fresh session can pick up the work.
argument-hint: "What will the next session be used for?"
disable-model-invocation: true
---

Write a handoff document so a fresh agent can continue this session's work in the portfolio repo. If the user passed arguments, treat them as the focus of the next session and tailor the document to it.

## Where it goes

- Work inside a project that has a `Handoffs/` folder (e.g. Black Moon `ESP32-S3-Relay-6CH/Handoffs/`): write it there as `YYYY-MM-DD-session-handoff.md`, adding `-2`, `-3` for later sessions the same day. Files there are immutable; newest wins.
- Anywhere else: write it to the OS temp directory, not the repo, and give the user the path.

This repo is public and employer-facing. A handoff saved in the repo is published with it, so write it as engineering notes a hiring manager could read.

## Shape

1. **Current state**: a full snapshot, never a diff against the last handoff. Branch, last commit, uncommitted changes, what is on the hardware (firmware version confirmed by boot banner, COM port, what is wired), and which stage or gate each active project is at.
2. **Continue here**: the one thing the next session does first, and any question the user still owes an answer to.
3. **This session**: what changed and what was verified, versus what was only compiled or assumed. Link each capture, decision, or commit by path.
4. **Next steps**, in order.
5. **Suggested skills**: which skills the next session should load (for example `/portfolio-audit` before a push).

## Rules

- Reference what already exists (stage `CONTEXT.md`, `Shared/Decisions/`, captures, commits) by path; point to it rather than copying it in.
- Mark what is verified on hardware versus what is only planned.
- Redact secrets and personal data: use `%USERPROFILE%` instead of a user path, and leave out API keys, passwords, emails, and phone numbers.
- When the session produced a hardware result, update the stage `CONTEXT.md` Status block too; the handoff points at it rather than replacing it.

#!/usr/bin/env node
// Stop hook: once a session's context passes THRESHOLD tokens, ask Claude to
// run the portfolio-handoff skill. Fires at most once per session.
//
// - Off unless the personal switch file .claude/auto-handoff.local says "on"
//   (gitignored; flipped with /auto-handoff on | off).
// - Context size comes from the last main-thread assistant entry in the
//   session transcript: input + cache creation + cache read tokens. The
//   transcript format is not documented by Claude Code; if it changes, this
//   hook goes quiet.
// - Any error means a quiet exit 0, so a broken hook never blocks a session.

"use strict";

const fs = require("fs");
const os = require("os");
const path = require("path");

const THRESHOLD = 150000;
const SWITCH_FILE = path.join(__dirname, "..", "auto-handoff.local");
const MARKER_DIR = path.join(os.tmpdir(), "claude-auto-handoff");

function quietExit() {
  process.exit(0);
}

function switchIsOn() {
  try {
    return fs.readFileSync(SWITCH_FILE, "utf8").trim().toLowerCase() === "on";
  } catch (e) {
    return false; // no file = off
  }
}

// Context tokens of one transcript line, or null if it isn't a usable
// main-thread assistant entry.
function usageOf(line) {
  if (!line.includes('"usage"')) return null;
  let entry;
  try {
    entry = JSON.parse(line);
  } catch (e) {
    return null;
  }
  if (!entry || entry.type !== "assistant" || entry.isSidechain === true) return null;
  const u = entry.message && entry.message.usage;
  if (!u) return null;
  const sum =
    (Number(u.input_tokens) || 0) +
    (Number(u.cache_creation_input_tokens) || 0) +
    (Number(u.cache_read_input_tokens) || 0);
  return sum > 0 ? sum : null;
}

// Read the transcript from the end in growing windows (transcripts reach
// tens of MB) and return the newest usage, or null.
function lastContextTokens(file) {
  const fd = fs.openSync(file, "r");
  try {
    const size = fs.fstatSync(fd).size;
    let windowSize = 256 * 1024;
    for (;;) {
      const start = Math.max(0, size - windowSize);
      const buf = Buffer.alloc(size - start);
      fs.readSync(fd, buf, 0, buf.length, start);
      const lines = buf.toString("utf8").split("\n");
      if (start > 0) lines.shift(); // first line may be cut off
      for (let i = lines.length - 1; i >= 0; i--) {
        const n = usageOf(lines[i]);
        if (n !== null) return n;
      }
      if (start === 0) return null;
      windowSize *= 4;
    }
  } finally {
    fs.closeSync(fd);
  }
}

function run(raw) {
  if (!switchIsOn()) return;

  const input = JSON.parse(raw);
  if (input.stop_hook_active) return;

  const sessionId = String(input.session_id || "").replace(/[^A-Za-z0-9_-]/g, "_");
  if (!sessionId || !input.transcript_path) return;

  const marker = path.join(MARKER_DIR, sessionId);
  if (fs.existsSync(marker)) return;

  const tokens = lastContextTokens(input.transcript_path);
  if (tokens === null || tokens < THRESHOLD) return;

  fs.mkdirSync(MARKER_DIR, { recursive: true });
  fs.writeFileSync(marker, new Date().toISOString() + " " + tokens + "\n");

  const n = tokens.toLocaleString("en-US");
  process.stdout.write(
    JSON.stringify({
      decision: "block",
      reason:
        "Auto-handoff: this session's context is at " + n + " tokens and has reached the " +
        THRESHOLD.toLocaleString("en-US") + "-token threshold. Run the portfolio-handoff " +
        "skill now on the current work, give the user the handoff's path, then stop. " +
        "This fires once per session.",
      systemMessage: "Auto-handoff: context at " + n + " tokens, writing a handoff.",
    })
  );
}

let raw = "";
const giveUp = setTimeout(quietExit, 5000); // never hang on stdin
process.stdin.setEncoding("utf8");
process.stdin.on("data", (chunk) => {
  raw += chunk;
});
process.stdin.on("end", () => {
  clearTimeout(giveUp);
  try {
    run(raw);
  } catch (e) {
    // quiet by design
  }
  quietExit();
});
process.stdin.on("error", quietExit);

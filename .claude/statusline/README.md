# Claude Code status line (backup)

This folder holds a backup copy of my Claude Code status line. It isn't wired into
this repo. The live copy is at `~/.claude/statusline.sh` and gets turned on in
`~/.claude/settings.json`, so it shows up in every project.

What it shows: `[Model] | tokens: 123,456 | 42% context`

The token count changes color as it climbs:

- green: under 100k
- yellow: 100k to 125k
- orange: 125k to 150k
- red: 150k and up

## Setting it up on a new PC

1. Install jq, the tool the script uses to read Claude Code's data:

   ```
   winget install jqlang.jq
   ```

2. Copy the script into your Claude folder (in Git Bash, from the repo root):

   ```
   cp .claude/statusline/statusline.sh ~/.claude/statusline.sh
   ```

3. Open `~/.claude/settings.json` and add this inside the outer `{ }`:

   ```json
   "statusLine": {
     "type": "command",
     "command": "bash ~/.claude/statusline.sh"
   }
   ```

4. Restart Claude Code.

If the status line comes up blank, Git Bash probably can't find jq. Run `jq --version`
in Git Bash. If it says "command not found", close and reopen the terminal so it
picks up the new PATH. The script also falls back to jq's winget install path on the
original PC (under the `jbrad` user), but that path won't exist on a PC with a
different username.

## Keeping the backup current

If you change `~/.claude/statusline.sh`, copy it back here and commit:

```
cp ~/.claude/statusline.sh .claude/statusline/statusline.sh
```

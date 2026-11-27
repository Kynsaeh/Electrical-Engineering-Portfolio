#!/bin/bash
# Read JSON data that Claude Code sends to stdin
input=$(cat)

# Prefer jq on PATH; fall back to the winget install location.
JQ="$(command -v jq 2>/dev/null || echo '/c/Users/jbrad/AppData/Local/Microsoft/WinGet/Packages/jqlang.jq_Microsoft.Winget.Source_8wekyb3d8bbwe/jq.exe')"

MODEL=$(printf '%s' "$input" | "$JQ" -r '.model.display_name // ""')
# "// 0" provides a fallback if the field is null
PCT=$(printf '%s' "$input" | "$JQ" -r '.context_window.used_percentage // 0' | cut -d. -f1)
# Token count: total_input_tokens (confirmed field), with fallbacks
TOKENS_RAW=$(printf '%s' "$input" | "$JQ" -r '
  .context_window as $cw
  | ( $cw.total_input_tokens
      // ( ($cw.current_usage // {})
           | ((.input_tokens // 0) + (.cache_creation_input_tokens // 0) + (.cache_read_input_tokens // 0)) )
      // 0 )')

# --- Colors --- (one per segment)
BOLD_PURPLE='\033[1;38;5;135m'   # model name
DIM='\033[0;90m'                 # separators
RESET='\033[0m'

# Context percentage is always white, regardless of tier
PCT_COLOR='\033[1;38;5;231m'

# Token count tier colors
GREEN='\033[1;38;5;114m'         # < 100k
YELLOW='\033[1;38;5;226m'        # 100k - 124,999
ORANGE='\033[1;38;5;208m'        # 125k - 149,999
RED='\033[1;38;5;196m'           # >= 150k

# Integer token count for the tier test (strip any decimals, default 0)
TOKENS_INT=${TOKENS_RAW%%.*}
case "$TOKENS_INT" in ''|*[!0-9]*) TOKENS_INT=0 ;; esac

if   [ "$TOKENS_INT" -ge 150000 ]; then TOK_COLOR="$RED"
elif [ "$TOKENS_INT" -ge 125000 ]; then TOK_COLOR="$ORANGE"
elif [ "$TOKENS_INT" -ge 100000 ]; then TOK_COLOR="$YELLOW"
else                                    TOK_COLOR="$GREEN"
fi

# Comma-format the token count
TOKENS_FMT=$(printf '%d' "$TOKENS_INT" \
  | awk '{ s=$0; r=""; while(length(s)>3){r=","substr(s,length(s)-2)r; s=substr(s,1,length(s)-3)}; print s r }')

printf "${BOLD_PURPLE}[%s]${RESET} ${DIM}|${RESET} ${TOK_COLOR}tokens: %s${RESET} ${DIM}|${RESET} ${PCT_COLOR}%s%% context${RESET}\n" \
  "$MODEL" "$TOKENS_FMT" "$PCT"

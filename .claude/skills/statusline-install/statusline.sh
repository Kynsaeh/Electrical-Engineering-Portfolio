#!/bin/bash
# Claude Code statusline: [Model] | tokens: N | P% context
# Installed by the statusline-install skill. Needs bash and jq on PATH.

# Read JSON data that Claude Code sends to stdin
input=$(cat)

MODEL=$(printf '%s' "$input" | jq -r '.model.display_name // ""')
# "// 0" provides a fallback if the field is null
PCT=$(printf '%s' "$input" | jq -r '.context_window.used_percentage // 0' | cut -d. -f1)
# Token count: total_input_tokens (confirmed field), with fallbacks
TOKENS_RAW=$(printf '%s' "$input" | jq -r '
  .context_window as $cw
  | ( $cw.total_input_tokens
      // ( ($cw.current_usage // {})
           | ((.input_tokens // 0) + (.cache_creation_input_tokens // 0) + (.cache_read_input_tokens // 0)) )
      // 0 )')

# --- Colors --- (one per segment)
BOLD_PURPLE='\033[1;38;5;135m'   # model name
DIM='\033[0;90m'                 # separators
RESET='\033[0m'

# Context percentage is always white
PCT_COLOR='\033[1;38;5;231m'

# Integer token count for the gradient (strip any decimals, default 0)
TOKENS_INT=${TOKENS_RAW%%.*}
case "$TOKENS_INT" in ''|*[!0-9]*) TOKENS_INT=0 ;; esac

# Token count color: a 24-bit gradient through the tier colors.
#   <= 75k  green   (135,215,135)
#   100k    yellow  (255,255,0)
#   125k    orange  (255,135,0)
#   >= 150k red     (255,0,0)
# Between anchors the color blends linearly.
lerp() { echo $(( $1 + ($2 - $1) * $3 / 25000 )); }
T=$TOKENS_INT
if   [ "$T" -ge 150000 ]; then R=255; G=0;   B=0
elif [ "$T" -ge 125000 ]; then f=$((T - 125000)); R=255; G=$(lerp 135 0 $f);   B=0
elif [ "$T" -ge 100000 ]; then f=$((T - 100000)); R=255; G=$(lerp 255 135 $f); B=0
elif [ "$T" -ge 75000 ];  then f=$((T - 75000));  R=$(lerp 135 255 $f); G=$(lerp 215 255 $f); B=$(lerp 135 0 $f)
else                           R=135; G=215; B=135
fi
TOK_COLOR="\033[1;38;2;${R};${G};${B}m"

# Comma-format the token count
TOKENS_FMT=$(printf '%d' "$TOKENS_INT" \
  | awk '{ s=$0; r=""; while(length(s)>3){r=","substr(s,length(s)-2)r; s=substr(s,1,length(s)-3)}; print s r }')

printf "${BOLD_PURPLE}[%s]${RESET} ${DIM}|${RESET} ${TOK_COLOR}tokens: %s${RESET} ${DIM}|${RESET} ${PCT_COLOR}%s%% context${RESET}\n" \
  "$MODEL" "$TOKENS_FMT" "$PCT"

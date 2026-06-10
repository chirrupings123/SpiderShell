#!/bin/sh
set -eu

SHELL_BIN="${1:-./bin/spidershell}"
TMPDIR_ROOT="${TMPDIR:-/tmp}/spidershell-test-$$"
mkdir -p "$TMPDIR_ROOT/home"
trap 'rm -rf "$TMPDIR_ROOT"' EXIT

export HOME="$TMPDIR_ROOT/home"

test "$("$SHELL_BIN" -c 'echo "Miles Morales"')" = "Miles Morales"
test "$("$SHELL_BIN" -c "printf 'b\\na\\nb\\n' | sort | uniq")" = "$(printf 'a\nb')"

"$SHELL_BIN" -c "echo first > $TMPDIR_ROOT/result"
"$SHELL_BIN" -c "echo second >> $TMPDIR_ROOT/result"
test "$(cat "$TMPDIR_ROOT/result")" = "$(printf 'first\nsecond')"

"$SHELL_BIN" -c "cat < $TMPDIR_ROOT/result" >/dev/null
"$SHELL_BIN" -c "sleep 0.01 &" >/dev/null
"$SHELL_BIN" -c "multiverse" | grep -q "SpiderShell v1.0.0"
test "$(printf 'cd /tmp\npwd\nexit\n' | "$SHELL_BIN" | tail -n 1)" = "$(cd /tmp && pwd -P)"

printf 'integration tests passed\n'

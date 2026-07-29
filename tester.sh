#!/usr/bin/env bash

set -uo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
cd -- "$ROOT_DIR" || exit 1

PS_BIN="$ROOT_DIR/push_swap"
CK_BIN="$ROOT_DIR/checker"
TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/pstester.XXXXXX")" || exit 1
trap 'rm -rf -- "$TMP_DIR"' EXIT INT TERM

MODE="default"
SEED="${PS_SEED:-4242}"
USE_COLOR=1
PASS=0
FAIL=0
SKIP=0
FAILED_NAMES=()
OPS_COUNT=0
PERF_MIN=0
PERF_MAX=0
PERF_AVG=0
PERF_BAD=0

MODES=("simple" "medium" "complex" "adaptive")
LIMIT_100_PASS=2000
LIMIT_100_GOOD=1500
LIMIT_100_BEST=700
LIMIT_500_PASS=12000
LIMIT_500_GOOD=8000
LIMIT_500_BEST=5500

usage()
{
	cat <<'EOF'
tester.sh - push_swap test suite

usage: ./tester.sh [mode] [options]

modes:
  (none)          build, makefile, repo, parser, permutations, sorting, 100/500
  --quick         fast subset, small benchmarks only
  --invalid       argument and error handling only
  --performance   operation-count statistics for 100 and 500 numbers
  --stress        long randomised correctness campaign
  --bonus         checker (bonus part) behaviour
  --valgrind      memory checks (requires valgrind)
  --all           every section, including norminette and valgrind

options:
  --seed N        seed of the number generator (default 4242)
  --no-color      plain output
  -h, --help      this text

exit status is 0 only when every executed check passed.
EOF
}

while [ $# -gt 0 ]; do
	case "$1" in
		--quick) MODE="quick" ;;
		--invalid) MODE="invalid" ;;
		--performance|--perf) MODE="performance" ;;
		--stress) MODE="stress" ;;
		--bonus) MODE="bonus" ;;
		--valgrind) MODE="valgrind" ;;
		--all|--full) MODE="all" ;;
		--seed) shift; SEED="${1:-4242}" ;;
		--no-color) USE_COLOR=0 ;;
		-h|--help) usage; exit 0 ;;
		*) printf 'unknown option: %s\n' "$1" >&2; usage >&2; exit 2 ;;
	esac
	shift
done

if [ "$USE_COLOR" -eq 1 ] && [ -t 1 ]; then
	C_R=$'\033[31m'; C_G=$'\033[32m'; C_Y=$'\033[33m'
	C_B=$'\033[36m'; C_D=$'\033[2m'; C_N=$'\033[0m'
else
	C_R=""; C_G=""; C_Y=""; C_B=""; C_D=""; C_N=""
fi

section() { printf '\n%s=== %s ===%s\n' "$C_B" "$1" "$C_N"; }
ok() { PASS=$((PASS + 1)); printf '  %s[ok]%s %s\n' "$C_G" "$C_N" "$1"; }
ko() { FAIL=$((FAIL + 1)); FAILED_NAMES+=("$1"); printf '  %s[KO]%s %s\n' "$C_R" "$C_N" "$1"; }
skip() { SKIP=$((SKIP + 1)); printf '  %s[--]%s %s\n' "$C_Y" "$C_N" "$1"; }
info() { printf '       %s%s%s\n' "$C_D" "$1" "$C_N"; }

AWK_BIN="$(command -v awk 2>/dev/null || true)"
SHUF_BIN="$(command -v shuf 2>/dev/null || true)"
VALGRIND_BIN="$(command -v valgrind 2>/dev/null || true)"
NORM_BIN=""
if command -v norminette >/dev/null 2>&1; then
	NORM_BIN="norminette"
elif command -v python3 >/dev/null 2>&1 && python3 -c "import norminette" >/dev/null 2>&1; then
	NORM_BIN="python3 -m norminette"
fi

REF_CHECKER=""
REF_KIND="none"

write_awk_checker()
{
	cat > "$TMP_DIR/check.awk" <<'EOF'
function swp(arr, sz,   t) { if (sz < 2) return; t = arr[1]; arr[1] = arr[2]; arr[2] = t }
function rot(arr, sz,   i, f) { if (sz < 2) return; f = arr[1]
	for (i = 1; i < sz; i++) arr[i] = arr[i + 1]; arr[sz] = f }
function rrot(arr, sz,   i, l) { if (sz < 2) return; l = arr[sz]
	for (i = sz; i > 1; i--) arr[i] = arr[i - 1]; arr[1] = l }
BEGIN {
	na = split(NUMS, a, " "); nb = 0; bad = 0
	while ((getline line < OPS) > 0) {
		if (line == "sa") swp(a, na)
		else if (line == "sb") swp(b, nb)
		else if (line == "ss") { swp(a, na); swp(b, nb) }
		else if (line == "ra") rot(a, na)
		else if (line == "rb") rot(b, nb)
		else if (line == "rr") { rot(a, na); rot(b, nb) }
		else if (line == "rra") rrot(a, na)
		else if (line == "rrb") rrot(b, nb)
		else if (line == "rrr") { rrot(a, na); rrot(b, nb) }
		else if (line == "pa") { if (nb > 0) {
			for (i = na; i >= 1; i--) a[i + 1] = a[i]
			a[1] = b[1]; na++
			for (i = 1; i < nb; i++) b[i] = b[i + 1]
			delete b[nb]; nb-- } }
		else if (line == "pb") { if (na > 0) {
			for (i = nb; i >= 1; i--) b[i + 1] = b[i]
			b[1] = a[1]; nb++
			for (i = 1; i < na; i++) a[i] = a[i + 1]
			delete a[na]; na-- } }
		else { bad = 1; break }
	}
	if (bad) { print "Error"; exit 0 }
	if (nb != 0) { print "KO"; exit 0 }
	for (i = 1; i < na; i++) if (a[i] + 0 > a[i + 1] + 0) { print "KO"; exit 0 }
	print "OK"
}
EOF
}

pick_checker()
{
	if [ -x "$ROOT_DIR/checker_linux" ] && "$ROOT_DIR/checker_linux" 1 </dev/null >/dev/null 2>&1; then
		REF_CHECKER="$ROOT_DIR/checker_linux"; REF_KIND="official checker_linux"
	elif [ -x "$ROOT_DIR/checker_Mac" ] && "$ROOT_DIR/checker_Mac" 1 </dev/null >/dev/null 2>&1; then
		REF_CHECKER="$ROOT_DIR/checker_Mac"; REF_KIND="official checker_Mac"
	elif [ -x "$CK_BIN" ]; then
		REF_CHECKER="$CK_BIN"; REF_KIND="bonus ./checker"
	elif [ -n "$AWK_BIN" ]; then
		write_awk_checker
		REF_CHECKER="awk"; REF_KIND="internal awk reference"
	fi
}

verify()
{
	local nums="$1"
	local ops_file="$2"
	if [ "$REF_CHECKER" = "awk" ]; then
		"$AWK_BIN" -v NUMS="$nums" -v OPS="$ops_file" -f "$TMP_DIR/check.awk" </dev/null
	else
		"$REF_CHECKER" $nums < "$ops_file" 2>/dev/null
	fi
}

gen_nums()
{
	local count="$1"
	local seed="$2"
	if [ -n "$AWK_BIN" ]; then
		"$AWK_BIN" -v n="$count" -v s="$seed" 'BEGIN {
			srand(s); c = 0
			while (c < n) {
				v = int(rand() * 4000001) - 2000000
				if (!(v in seen)) { seen[v] = 1; printf "%d ", v; c++ }
			}
		}'
	elif [ -n "$SHUF_BIN" ]; then
		"$SHUF_BIN" -i -2000000-2000000 -n "$count" | tr '\n' ' '
	else
		local i=0 v out=""
		while [ "$i" -lt "$count" ]; do
			v=$(( (RANDOM * 32768 + RANDOM) % 4000001 - 2000000 ))
			case " $out " in *" $v "*) continue ;; esac
			out="$out $v"; i=$((i + 1))
		done
		printf '%s' "${out# }"
	fi
}

ordered_nums()
{
	"$AWK_BIN" -v n="$1" -v dir="$2" 'BEGIN {
		if (dir > 0) { for (i = 0; i < n; i++) printf "%d ", i }
		else { for (i = n - 1; i >= 0; i--) printf "%d ", i }
	}'
}

nearly_sorted()
{
	"$AWK_BIN" -v n="$1" -v k="$2" -v s="$SEED" 'BEGIN {
		srand(s)
		for (i = 0; i < n; i++) v[i] = i
		for (j = 0; j < k; j++) {
			p = int(rand() * n); q = int(rand() * n)
			t = v[p]; v[p] = v[q]; v[q] = t
		}
		for (i = 0; i < n; i++) printf "%d ", v[i]
	}'
}

sort_and_verify()
{
	local label="$1"
	local flag="$2"
	local nums="$3"
	local out="$TMP_DIR/ops.txt"
	if ! "$PS_BIN" $flag $nums > "$out" 2>"$TMP_DIR/err.txt"; then
		ko "$label: push_swap exited with a non zero status"
		return 1
	fi
	if [ -s "$TMP_DIR/err.txt" ]; then
		ko "$label: unexpected output on stderr"
		return 1
	fi
	local res
	res="$(verify "$nums" "$out")"
	if [ "$res" != "OK" ]; then
		ko "$label: checker answered '${res:-<empty>}'"
		return 1
	fi
	OPS_COUNT="$(wc -l < "$out" | tr -d ' ')"
	return 0
}

test_build()
{
	section "build"
	if ! command -v make >/dev/null 2>&1; then
		ko "make is not available"
		return 1
	fi
	if make re > "$TMP_DIR/build.log" 2>&1; then
		ok "make re"
	else
		ko "make re failed"
		tail -20 "$TMP_DIR/build.log" | sed 's/^/       /'
		return 1
	fi
	if grep -qE ' (warning|error):' "$TMP_DIR/build.log"; then
		ko "compilation emitted warnings or errors"
		grep -E ' (warning|error):' "$TMP_DIR/build.log" | head -10 | sed 's/^/       /'
	else
		ok "clean compilation with -Wall -Wextra -Werror"
	fi
	if [ -x "$PS_BIN" ]; then
		ok "push_swap binary produced"
	else
		ko "push_swap binary missing"
		return 1
	fi
	make bonus > "$TMP_DIR/bonus.log" 2>&1
	return 0
}

test_makefile()
{
	section "makefile"
	local out
	out="$(make 2>&1)"
	if printf '%s' "$out" | grep -q "Nothing to be done"; then
		ok "make does not relink"
	else
		ko "make relinks when everything is up to date"
	fi
	if make bonus > "$TMP_DIR/bonus.log" 2>&1 && [ -x "$CK_BIN" ]; then
		ok "make bonus produces ./checker"
	else
		ko "make bonus failed"
		tail -10 "$TMP_DIR/bonus.log" | sed 's/^/       /'
	fi
	out="$(make bonus 2>&1)"
	if printf '%s' "$out" | grep -q "Nothing to be done"; then
		ok "make bonus does not relink"
	else
		ko "make bonus relinks when everything is up to date"
	fi
	make clean >/dev/null 2>&1
	if [ "$(find . -name '*.o' | wc -l)" -eq 0 ]; then
		ok "make clean removes every object file"
	else
		ko "make clean left object files behind"
	fi
	make fclean >/dev/null 2>&1
	if [ ! -e "$PS_BIN" ] && [ ! -e "$CK_BIN" ]; then
		ok "make fclean removes both binaries"
	else
		ko "make fclean left binaries behind"
	fi
	make >/dev/null 2>&1
	make bonus >/dev/null 2>&1
	if [ -x "$PS_BIN" ] && [ -x "$CK_BIN" ]; then
		ok "both binaries rebuilt after fclean"
	else
		ko "rebuild after fclean failed"
	fi
}

test_repo()
{
	section "repository"
	if [ -s README.md ]; then
		ok "README.md present and not empty"
		if head -1 README.md | grep -qE '^\*.*42 curriculum.*\*$'; then
			ok "README first line follows the required italic sentence"
		else
			ko "README first line must be the italic 42 curriculum sentence"
		fi
		local sec
		for sec in Description Instructions Resources; do
			if grep -qiE "^#+ .*$sec" README.md; then
				ok "README has a '$sec' section"
			else
				ko "README is missing the '$sec' section"
			fi
		done
	else
		ko "README.md missing or empty"
	fi
	if grep -rn "stdio.h" --include="*.c" --include="*.h" . >/dev/null 2>&1; then
		ko "stdio.h is included somewhere in the sources"
	else
		ok "no stdio.h in the sources"
	fi
	if [ -d .git ]; then
		if git ls-files 2>/dev/null | grep -qE '\.o$|^push_swap$|^checker$'; then
			ko "binaries or object files are tracked by git"
		else
			ok "no binaries or object files tracked by git"
		fi
	else
		skip "not a git repository"
	fi
}

test_norm()
{
	section "norminette"
	if [ -z "$NORM_BIN" ]; then
		skip "norminette is not installed"
		return 0
	fi
	local out
	out="$($NORM_BIN main.c checker_bonus.c includes srcs 2>&1 \
		| grep -v ': OK!' | grep -v 'Setting locale')"
	if [ -z "$out" ]; then
		ok "norminette clean on every source file"
	else
		ko "norminette reported problems"
		printf '%s\n' "$out" | head -20 | sed 's/^/       /'
	fi
}

expect_error()
{
	local label="$1"
	shift
	local out err
	out="$("$PS_BIN" "$@" 2>"$TMP_DIR/e.txt")"
	err="$(cat "$TMP_DIR/e.txt")"
	if [ "$err" = "Error" ] && [ -z "$out" ]; then
		ok "$label"
	else
		ko "$label (stdout='$out' stderr='$err')"
	fi
}

expect_silent()
{
	local label="$1"
	shift
	local out err
	out="$("$PS_BIN" "$@" 2>"$TMP_DIR/e.txt")"
	err="$(cat "$TMP_DIR/e.txt")"
	if [ -z "$out" ] && [ -z "$err" ]; then
		ok "$label"
	else
		ko "$label (stdout='$out' stderr='$err')"
	fi
}

test_errors()
{
	section "arguments and error handling"
	expect_silent "no argument prints nothing"
	expect_silent "already sorted prints nothing" 1 2 3 4 5
	expect_silent "a single value prints nothing" 42
	expect_silent "a selector without values prints nothing" --simple
	expect_error "empty string" ""
	expect_error "string of spaces" "   "
	expect_error "letters" 1 two 3
	expect_error "digits glued to letters" 12abc 2 3
	expect_error "decimal value" 1.0 2 3
	expect_error "lone minus" - 2 3
	expect_error "lone plus" + 2 3
	expect_error "two minus signs" -- 2 3
	expect_error "sign written twice" ++1 2 3
	expect_error "mixed signs" +-1 2 3
	expect_error "duplicate inside one argument" "1 2 2 3"
	expect_error "duplicate across arguments" "1 2" "3 1"
	expect_error "above INT_MAX" 2147483648 1
	expect_error "below INT_MIN" -2147483649 1
	expect_error "number far beyond long" 99999999999999999999 1
	expect_error "unknown flag" --nope 3 2 1
	expect_error "tab as separator" "$(printf '1\t2')" 3
	if [ -n "$("$PS_BIN" 2147483647 -2147483648 0 2>/dev/null)" ]; then
		ok "INT_MAX and INT_MIN accepted"
	else
		ko "INT_MAX or INT_MIN rejected"
	fi
	if "$PS_BIN" "  3   1   2  " 2>/dev/null | grep -q .; then
		ok "extra spaces inside one argument accepted"
	else
		ko "extra spaces inside one argument rejected"
	fi
	if "$PS_BIN" "3 2" 1 2>/dev/null | grep -q .; then
		ok "mixed argument formats accepted"
	else
		ko "mixed argument formats rejected"
	fi
	if "$PS_BIN" --bench --medium "3 2 1" >/dev/null 2>&1; then
		ok "several flags combined with values"
	else
		ko "several flags combined with values"
	fi
}

test_identity()
{
	section "output format and strategy selection"
	local nums out m
	nums="$(gen_nums 40 "$SEED")"
	out="$("$PS_BIN" $nums)"
	if printf '%s\n' "$out" | grep -qvE '^(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr)$'; then
		ko "stdout contains something that is not a valid operation"
	else
		ok "stdout only contains valid operations"
	fi
	for m in "${MODES[@]}"; do
		if "$PS_BIN" "--$m" $nums >/dev/null 2>&1; then
			ok "selector --$m accepted"
		else
			ko "selector --$m rejected"
		fi
	done
	local bench
	bench="$("$PS_BIN" --bench $nums 2>&1 >/dev/null)"
	if printf '%s' "$bench" | grep -q "disorder" \
		&& printf '%s' "$bench" | grep -q "strategy" \
		&& printf '%s' "$bench" | grep -q "total_ops" \
		&& printf '%s' "$bench" | grep -q "rrr"; then
		ok "--bench reports disorder, strategy, totals and every operation"
	else
		ko "--bench output is incomplete"
	fi
	if [ -z "$("$PS_BIN" $nums 2>&1 >/dev/null)" ]; then
		ok "nothing is written to stderr without --bench"
	else
		ko "the program writes to stderr without --bench"
	fi
	local total ops
	total="$(printf '%s' "$bench" | grep total_ops | tr -cd '0-9')"
	ops="$("$PS_BIN" --bench $nums 2>/dev/null | wc -l | tr -d ' ')"
	if [ "$total" = "$ops" ]; then
		ok "benchmark counter matches the emitted operations ($ops)"
	else
		ko "benchmark counter ($total) differs from emitted operations ($ops)"
	fi
}

test_permutations()
{
	local max="$1"
	section "exhaustive permutations of 2 to $max values"
	if [ -z "$AWK_BIN" ]; then
		skip "awk is required to enumerate permutations"
		return 0
	fi
	local n m worst bad count nums res c
	for n in $(seq 2 "$max"); do
		"$AWK_BIN" -v n="$n" 'function perm(k,   i, t, s) {
			if (k == n) { s = ""; for (i = 1; i <= n; i++) s = s v[i] " "; print s; return }
			for (i = k + 1; i <= n; i++) {
				t = v[k + 1]; v[k + 1] = v[i]; v[i] = t
				perm(k + 1)
				t = v[k + 1]; v[k + 1] = v[i]; v[i] = t
			}
		}
		BEGIN { for (i = 1; i <= n; i++) v[i] = i; perm(0) }' > "$TMP_DIR/perms.txt"
		for m in "" "--simple" "--medium" "--complex" "--adaptive"; do
			worst=0; bad=0; count=0
			while IFS= read -r nums; do
				count=$((count + 1))
				"$PS_BIN" $m $nums > "$TMP_DIR/ops.txt" 2>/dev/null
				res="$(verify "$nums" "$TMP_DIR/ops.txt")"
				[ "$res" = "OK" ] || bad=$((bad + 1))
				c="$(wc -l < "$TMP_DIR/ops.txt" | tr -d ' ')"
				[ "$c" -gt "$worst" ] && worst="$c"
			done < "$TMP_DIR/perms.txt"
			if [ "$bad" -eq 0 ]; then
				ok "n=$n ${m:-default}: $count permutations sorted, worst case $worst ops"
			else
				ko "n=$n ${m:-default}: $bad of $count permutations not sorted"
			fi
		done
	done
}

test_random()
{
	local rounds="$1"
	section "randomised sorting (seed $SEED)"
	local i size nums bad total worst best m
	for size in 2 3 5 10 47 100 251 500; do
		bad=0; total=0; worst=0; best=999999999
		for ((i = 0; i < rounds; i++)); do
			nums="$(gen_nums "$size" "$((SEED + i * 31 + size))")"
			if sort_and_verify "size $size run $i" "" "$nums"; then
				total=$((total + OPS_COUNT))
				[ "$OPS_COUNT" -gt "$worst" ] && worst="$OPS_COUNT"
				[ "$OPS_COUNT" -lt "$best" ] && best="$OPS_COUNT"
			else
				bad=$((bad + 1))
			fi
		done
		if [ "$bad" -eq 0 ]; then
			ok "size $size: $rounds runs sorted (min $best, max $worst, avg $((total / rounds)))"
		else
			ko "size $size: $bad of $rounds runs failed"
		fi
	done
	section "special input shapes"
	local asc desc almost
	asc="$(ordered_nums 200 1)"
	desc="$(ordered_nums 200 -1)"
	almost="$(nearly_sorted 200 4)"
	if sort_and_verify "sorted input" "" "$asc"; then
		if [ "$OPS_COUNT" -eq 0 ]; then
			ok "an already sorted stack emits 0 operations"
		else
			ko "an already sorted stack emitted $OPS_COUNT operations"
		fi
	fi
	if sort_and_verify "reverse input" "" "$desc"; then
		ok "reverse sorted input of 200 values ($OPS_COUNT ops)"
	fi
	if sort_and_verify "almost sorted input" "" "$almost"; then
		ok "almost sorted input of 200 values ($OPS_COUNT ops)"
	fi
	for m in "${MODES[@]}"; do
		if sort_and_verify "--$m on reverse input" "--$m" "$desc"; then
			ok "--$m sorts a reverse ordered stack ($OPS_COUNT ops)"
		fi
	done
	for m in "${MODES[@]}"; do
		if sort_and_verify "--$m on almost sorted input" "--$m" "$almost"; then
			ok "--$m sorts an almost sorted stack ($OPS_COUNT ops)"
		fi
	done
}

perf_run()
{
	local size="$1"
	local rounds="$2"
	local flag="$3"
	local i nums
	PERF_MIN=999999999; PERF_MAX=0; PERF_BAD=0
	local total=0
	for ((i = 0; i < rounds; i++)); do
		nums="$(gen_nums "$size" "$((SEED + i * 977 + size))")"
		if sort_and_verify "performance $size ${flag:-default}" "$flag" "$nums"; then
			total=$((total + OPS_COUNT))
			[ "$OPS_COUNT" -lt "$PERF_MIN" ] && PERF_MIN="$OPS_COUNT"
			[ "$OPS_COUNT" -gt "$PERF_MAX" ] && PERF_MAX="$OPS_COUNT"
		else
			PERF_BAD=$((PERF_BAD + 1))
		fi
	done
	PERF_AVG=$((total / rounds))
}

grade()
{
	if [ "$1" -lt "$2" ]; then printf 'EXCELLENT'
	elif [ "$1" -lt "$3" ]; then printf 'good'
	elif [ "$1" -lt "$4" ]; then printf 'pass'
	else printf 'OVER LIMIT'; fi
}

perf_section()
{
	local size="$1" rounds="$2" best="$3" good="$4" limit="$5"
	local flag g
	for flag in "" "--simple" "--medium" "--complex"; do
		perf_run "$size" "$rounds" "$flag"
		if [ "$PERF_BAD" -ne 0 ]; then
			ko "$size numbers ${flag:-default}: $PERF_BAD of $rounds runs did not sort"
			continue
		fi
		g="$(grade "$PERF_MAX" "$best" "$good" "$limit")"
		if [ "$g" = "OVER LIMIT" ] && [ -z "$flag" ]; then
			ko "$size numbers default: worst case $PERF_MAX reaches the $limit limit"
		elif [ "$g" = "OVER LIMIT" ]; then
			ok "$size numbers $flag: min $PERF_MIN max $PERF_MAX avg $PERF_AVG -> above the graded limits, expected for this class"
		else
			ok "$size numbers ${flag:-default}: min $PERF_MIN max $PERF_MAX avg $PERF_AVG -> $g"
		fi
	done
}

test_perf()
{
	local rounds="$1"
	section "performance over $rounds runs per configuration"
	perf_section 100 "$rounds" "$LIMIT_100_BEST" "$LIMIT_100_GOOD" "$LIMIT_100_PASS"
	perf_section 500 "$rounds" "$LIMIT_500_BEST" "$LIMIT_500_GOOD" "$LIMIT_500_PASS"
	info "100 values: < $LIMIT_100_BEST excellent, < $LIMIT_100_GOOD good, < $LIMIT_100_PASS pass"
	info "500 values: < $LIMIT_500_BEST excellent, < $LIMIT_500_GOOD good, < $LIMIT_500_PASS pass"
}

test_stress()
{
	local rounds="$1"
	section "stress campaign of $rounds runs (seed $SEED)"
	local sizes=(1 2 3 4 5 6 7 8 9 13 21 34 55 89 100 144 233 377 500)
	local i size flag nums bad=0 good=0
	for ((i = 0; i < rounds; i++)); do
		size="${sizes[$((i % ${#sizes[@]}))]}"
		flag=""
		case $((i % 4)) in
			1) flag="--simple" ;;
			2) flag="--medium" ;;
			3) flag="--complex" ;;
		esac
		nums="$(gen_nums "$size" "$((SEED + i * 7919))")"
		"$PS_BIN" $flag $nums > "$TMP_DIR/ops.txt" 2>"$TMP_DIR/e.txt"
		if [ -s "$TMP_DIR/e.txt" ]; then
			ko "stress run $i (size $size ${flag:-default}) wrote to stderr"
			bad=$((bad + 1)); continue
		fi
		if [ "$(verify "$nums" "$TMP_DIR/ops.txt")" != "OK" ]; then
			ko "stress run $i (size $size ${flag:-default}) did not sort"
			printf '%s\n' "$nums" > "$ROOT_DIR/tester_failed_input_$i.txt"
			info "failing input saved as tester_failed_input_$i.txt"
			bad=$((bad + 1)); continue
		fi
		good=$((good + 1))
	done
	if [ "$bad" -eq 0 ]; then
		ok "$good randomised runs sorted correctly"
	else
		ko "$bad of $rounds stress runs failed"
	fi
	local nums
	nums="$(gen_nums 1000 "$SEED")"
	if sort_and_verify "1000 values" "" "$nums"; then
		ok "1000 values sorted ($OPS_COUNT ops)"
	fi
	nums="$(nearly_sorted 500 2)"
	if sort_and_verify "500 almost sorted values" "" "$nums"; then
		ok "500 almost sorted values ($OPS_COUNT ops)"
	fi
}

checker_case()
{
	local label="$1" input="$2" want_out="$3" want_err="$4"
	shift 4
	local out err
	out="$(printf '%b' "$input" | "$CK_BIN" "$@" 2>"$TMP_DIR/e.txt")"
	err="$(cat "$TMP_DIR/e.txt")"
	if [ "$out" = "$want_out" ] && [ "$err" = "$want_err" ]; then
		ok "$label"
	else
		ko "$label (out='$out' err='$err', expected out='$want_out' err='$want_err')"
	fi
}

test_bonus()
{
	section "bonus checker"
	if [ ! -x "$CK_BIN" ]; then
		make bonus >/dev/null 2>&1
	fi
	if [ ! -x "$CK_BIN" ]; then
		ko "make bonus did not produce ./checker"
		return 1
	fi
	ok "./checker is built"
	checker_case "valid sequence answers OK" "rra\npb\nsa\nrra\npa\n" "OK" "" 3 2 1 0
	checker_case "wrong sequence answers KO" "sa\nrra\npb\n" "KO" "" 3 2 1 0
	checker_case "no instruction on a sorted stack answers OK" "" "OK" "" 1 2 3
	checker_case "no instruction on an unsorted stack answers KO" "" "KO" "" 3 2 1
	checker_case "stack b left non empty answers KO" "pb\n" "KO" "" 2 1
	checker_case "unknown instruction answers Error" "sa\nzz\n" "" "Error" 3 2 1
	checker_case "empty line answers Error" "sa\n\nra\n" "" "Error" 3 2 1
	checker_case "trailing space answers Error" "sa \n" "" "Error" 3 2 1
	checker_case "uppercase instruction answers Error" "SA\n" "" "Error" 3 2 1
	checker_case "overlong line answers Error" "sasasasasasa\n" "" "Error" 3 2 1
	checker_case "missing final newline still runs" "sa" "OK" "" 2 1
	checker_case "invalid argument answers Error" "" "" "Error" 3 2 one 0
	checker_case "empty argument answers Error" "" "" "Error" "" 1
	checker_case "duplicate answers Error" "" "" "Error" 1 1
	checker_case "value out of range answers Error" "" "" "Error" 2147483648 1
	checker_case "strategy flags are refused" "" "" "Error" --simple 3 2 1
	checker_case "every operation is accepted" \
		"pb\npb\nsa\nsb\nss\nra\nrb\nrr\nrra\nrrb\nrrr\npa\npa\n" "KO" "" 3 1 2
	if [ -z "$("$CK_BIN" 2>&1)" ]; then
		ok "no argument prints nothing"
	else
		ko "no argument produced output"
	fi
	local size nums m out
	for size in 5 100 500; do
		nums="$(gen_nums "$size" "$((SEED + size))")"
		for m in "" "--simple" "--medium" "--complex" "--adaptive"; do
			out="$("$PS_BIN" $m $nums | "$CK_BIN" $nums)"
			if [ "$out" = "OK" ]; then
				ok "push_swap ${m:-default} $size values piped into checker answers OK"
			else
				ko "push_swap ${m:-default} $size values piped into checker answered '$out'"
			fi
		done
	done
	if [ -x "$ROOT_DIR/checker_linux" ] && [ "$REF_CHECKER" != "$CK_BIN" ]; then
		local i ours theirs
		for i in 1 2 3; do
			nums="$(gen_nums 80 "$((SEED + i * 13))")"
			"$PS_BIN" $nums > "$TMP_DIR/ops.txt"
			ours="$("$CK_BIN" $nums < "$TMP_DIR/ops.txt")"
			theirs="$("$ROOT_DIR/checker_linux" $nums < "$TMP_DIR/ops.txt")"
			printf 'sa\n' >> "$TMP_DIR/ops.txt"
			ours="$ours/$("$CK_BIN" $nums < "$TMP_DIR/ops.txt")"
			theirs="$theirs/$("$ROOT_DIR/checker_linux" $nums < "$TMP_DIR/ops.txt")"
			if [ "$ours" = "$theirs" ]; then
				ok "same verdicts as checker_linux on run $i ($ours)"
			else
				ko "verdicts differ from checker_linux on run $i (ours=$ours official=$theirs)"
			fi
		done
	else
		skip "cross-check with checker_linux not available"
	fi
}

vg_case()
{
	local label="$1"
	shift
	"$VALGRIND_BIN" -q --leak-check=full --show-leak-kinds=all \
		--errors-for-leak-kinds=all --error-exitcode=99 \
		--log-file="$TMP_DIR/vg.log" "$@" >/dev/null 2>/dev/null
	local code=$?
	if [ "$code" -eq 99 ] || [ -s "$TMP_DIR/vg.log" ]; then
		ko "$label"
		head -15 "$TMP_DIR/vg.log" | sed 's/^/       /'
	else
		ok "$label"
	fi
}

test_valgrind()
{
	section "memory"
	if [ -z "$VALGRIND_BIN" ]; then
		skip "valgrind is not installed"
		return 0
	fi
	local nums
	nums="$(gen_nums 120 "$SEED")"
	vg_case "push_swap default strategy" "$PS_BIN" $nums
	vg_case "push_swap --simple" "$PS_BIN" --simple $nums
	vg_case "push_swap --medium" "$PS_BIN" --medium $nums
	vg_case "push_swap --complex" "$PS_BIN" --complex $nums
	vg_case "push_swap --bench" "$PS_BIN" --bench $nums
	vg_case "push_swap on a sorted stack" "$PS_BIN" 1 2 3 4 5
	vg_case "push_swap without arguments" "$PS_BIN"
	vg_case "push_swap with a letter" "$PS_BIN" 1 two 3
	vg_case "push_swap with a duplicate" "$PS_BIN" 1 2 2
	vg_case "push_swap with a value out of range" "$PS_BIN" 2147483648 1
	vg_case "push_swap with an empty argument" "$PS_BIN" ""
	vg_case "push_swap with an unknown flag" "$PS_BIN" --nope 1 2
	if [ -x "$CK_BIN" ]; then
		"$PS_BIN" $nums > "$TMP_DIR/ops.txt"
		"$VALGRIND_BIN" -q --leak-check=full --show-leak-kinds=all \
			--errors-for-leak-kinds=all --error-exitcode=99 \
			--log-file="$TMP_DIR/vg.log" "$CK_BIN" $nums \
			< "$TMP_DIR/ops.txt" >/dev/null 2>/dev/null
		if [ $? -eq 99 ] || [ -s "$TMP_DIR/vg.log" ]; then
			ko "checker on a valid sequence"
			head -15 "$TMP_DIR/vg.log" | sed 's/^/       /'
		else
			ok "checker on a valid sequence"
		fi
		printf 'sa\nzz\n' > "$TMP_DIR/bad.txt"
		"$VALGRIND_BIN" -q --leak-check=full --show-leak-kinds=all \
			--errors-for-leak-kinds=all --error-exitcode=99 \
			--log-file="$TMP_DIR/vg.log" "$CK_BIN" 3 2 1 \
			< "$TMP_DIR/bad.txt" >/dev/null 2>/dev/null
		if [ $? -eq 99 ] || [ -s "$TMP_DIR/vg.log" ]; then
			ko "checker on an invalid instruction"
		else
			ok "checker on an invalid instruction"
		fi
	else
		skip "./checker is not built"
	fi
}

summary()
{
	printf '\n%s=== summary ===%s\n' "$C_B" "$C_N"
	printf '  passed : %s%s%s\n' "$C_G" "$PASS" "$C_N"
	printf '  failed : %s%s%s\n' "$C_R" "$FAIL" "$C_N"
	printf '  skipped: %s%s%s\n' "$C_Y" "$SKIP" "$C_N"
	if [ "$FAIL" -gt 0 ]; then
		printf '\n  failing checks:\n'
		local name
		for name in "${FAILED_NAMES[@]}"; do
			printf '   - %s\n' "$name"
		done
		return 1
	fi
	return 0
}

printf '%spush_swap tester%s   mode=%s   seed=%s\n' "$C_B" "$C_N" "$MODE" "$SEED"

if ! test_build; then
	summary
	exit 1
fi

pick_checker
info "reference checker: $REF_KIND"
if [ -z "$REF_CHECKER" ]; then
	ko "no checker available, correctness cannot be verified"
	summary
	exit 1
fi

case "$MODE" in
	quick)
		test_errors
		test_identity
		test_permutations 4
		test_random 3
		test_perf 3
		;;
	invalid)
		test_errors
		;;
	performance)
		test_perf 20
		;;
	stress)
		test_stress 160
		;;
	bonus)
		test_bonus
		;;
	valgrind)
		test_valgrind
		;;
	all)
		test_makefile
		test_repo
		test_norm
		test_errors
		test_identity
		test_permutations 5
		test_random 8
		test_perf 20
		test_stress 160
		test_bonus
		test_valgrind
		;;
	*)
		test_makefile
		test_repo
		test_errors
		test_identity
		test_permutations 5
		test_random 5
		test_perf 10
		;;
esac

summary
exit $?

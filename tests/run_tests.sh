#!/bin/bash
# =============================================================================
#  miniRT - parsing test suite        TEST PROGRAM, not part of the submission
#
#  ./tests/run_tests.sh            unit tests + every scene + argument cases
#  ./tests/run_tests.sh -v         also print what each valid scene parsed to
#  ./tests/run_tests.sh -l         also run valgrind on every case
#
#  Builds its own binary from the parsing + math sources only. MiniLibX is
#  never linked, so this runs green even when the rendering half is broken.
# =============================================================================

cd "$(dirname "$0")/.." || exit 1

VERBOSE=0
LEAKCHECK=0
for a in "$@"; do
	[ "$a" = "-v" ] && VERBOSE=1
	[ "$a" = "-l" ] && LEAKCHECK=1
done

BIN=/tmp/minirt_parse_test
UNIT=/tmp/minirt_unit_test
PASS=0
FAIL=0
RED=$'\033[31m'; GRN=$'\033[32m'; YEL=$'\033[33m'; OFF=$'\033[0m'

ok()   { PASS=$((PASS+1)); }
bad()  { FAIL=$((FAIL+1)); printf "  %sFAIL%s %s\n" "$RED" "$OFF" "$1"; }

# ---------------------------------------------------------------- build ----
echo "=== building ==="
if ! make -C libft > /tmp/libft_build.log 2>&1; then
	echo "${RED}libft failed to build:${OFF}"
	tail -5 /tmp/libft_build.log
	exit 1
fi
# Find the archive: most libfts produce libft.a, a few name it differently.
LIBFT_A=$(ls libft/*.a 2>/dev/null | head -1)
if [ -z "$LIBFT_A" ]; then
	echo "${RED}no .a found in libft/ after running its Makefile${OFF}"
	exit 1
fi
# The parser needs exactly one symbol from outside src/parsing + libft:
# vec_norm, called by validate.c. Use the real one when src/math/ is there,
# otherwise fall back to the test stub so this suite runs on the 12 parsing
# files alone.
if ls src/math/*.c > /dev/null 2>&1; then
	VEC_SRC=$(ls src/math/*.c)
	VEC_NOTE="src/math/*.c (the real shared maths)"
else
	VEC_SRC="tests/vec_stub.c"
	VEC_NOTE="tests/vec_stub.c (stub - src/math/ not present yet)"
fi

cc -Wall -Wextra -Werror -Iinclude -Ilibft -o "$BIN" \
	tests/parse_main.c src/parsing/*.c $VEC_SRC "$LIBFT_A" -lm || {
	echo "${RED}parse test binary failed to build${OFF}"; exit 1; }
cc -Wall -Wextra -Werror -Iinclude -Ilibft -o "$UNIT" \
	tests/unit_main.c tests/unit_atod.c tests/unit_values.c \
	src/parsing/*.c $VEC_SRC "$LIBFT_A" -lm || {
	echo "${RED}unit test binary failed to build${OFF}"; exit 1; }
echo "both test binaries built clean with -Wall -Wextra -Werror"
echo "  sources : src/parsing/*.c (12 files) + $LIBFT_A"
echo "  vec_norm: $VEC_NOTE"
echo

# ----------------------------------------------------------- unit tests ----
"$UNIT" || FAIL=$((FAIL+1))
echo

# ------------------------------------------------------- valid scenes ------
# Must exit 0 and print nothing on stderr.
echo "=== valid scenes (expect exit 0, empty stderr) ==="
for f in scenes/*.rt; do
	err=$("$BIN" "$f" 2>&1 >/dev/null)
	code=$?
	if [ $code -ne 0 ]; then
		bad "$(basename "$f") exited $code: $err"
	elif [ -n "$err" ]; then
		bad "$(basename "$f") wrote to stderr: $err"
	else
		ok
		[ $VERBOSE -eq 1 ] && { echo "--- $(basename "$f")"; "$BIN" "$f"; }
	fi
done
echo "  $PASS/$(ls scenes/*.rt | wc -l) valid scenes accepted"
echo

# ------------------------------------------------------ invalid scenes -----
# Must exit 1, and stderr must start with exactly "Error" on its own line.
echo "=== invalid scenes (expect exit 1, stderr starting with Error) ==="
BEFORE=$FAIL
for f in bad_scenes/*.rt; do
	err=$("$BIN" "$f" 2>&1 >/dev/null)
	code=$?
	first=$(printf '%s' "$err" | head -1)
	if [ $code -eq 0 ]; then
		bad "$(basename "$f") was ACCEPTED but should be rejected"
	elif [ "$first" != "Error" ]; then
		bad "$(basename "$f") stderr line 1 is '$first', expected 'Error'"
	elif [ "$(printf '%s' "$err" | wc -l)" -lt 1 ]; then
		bad "$(basename "$f") printed Error with no explanation"
	else
		ok
		[ $VERBOSE -eq 1 ] && printf "  %-20s %s\n" "$(basename "$f")" \
			"$(printf '%s' "$err" | sed -n 2p)"
	fi
done
echo "  $(( $(ls bad_scenes/*.rt | wc -l) - FAIL + BEFORE ))/$(ls bad_scenes/*.rt | wc -l) invalid scenes rejected"
echo

# ------------------------------------------------------ argument cases -----
echo "=== argument handling ==="
check_arg() {
	# $1 = description, $2 = expected exit, rest = argv
	desc="$1"; want="$2"; shift 2
	"$BIN" "$@" >/dev/null 2>&1
	got=$?
	if [ "$got" -ne "$want" ]; then
		bad "$desc: exit $got, expected $want"
	else
		ok
	fi
}
check_arg "no argument"        1
check_arg "two arguments"      1 scenes/minimal.rt scenes/minimal.rt
check_arg "wrong extension"    1 scenes/minimal.txt
check_arg "bare .rt name"      1 .rt
check_arg "nonexistent file"   1 definitely_not_here.rt
check_arg "a directory"        1 scenes
mkdir -p /tmp/rt_dir_test.rt
check_arg "directory named .rt" 1 /tmp/rt_dir_test.rt
rmdir /tmp/rt_dir_test.rt
check_arg "valid scene"        0 scenes/minimal.rt
echo "  argument cases done"
echo

# ----------------------------------------------------------- leak check ----
if [ $LEAKCHECK -eq 1 ]; then
	echo "=== valgrind ==="
	if ! command -v valgrind > /dev/null 2>&1; then
		echo "  ${YEL}valgrind not installed, skipping${OFF}"
	else
		for f in scenes/*.rt bad_scenes/*.rt; do
			out=$(valgrind --leak-check=full --error-exitcode=42 \
				"$BIN" "$f" 2>&1 >/dev/null)
			if [ $? -eq 42 ]; then
				bad "valgrind on $(basename "$f")"
				printf '%s\n' "$out" | grep -E "lost|Invalid" | head -4
			else
				ok
			fi
		done
		echo "  valgrind done"
	fi
	echo
fi

# ----------------------------------------------------------- norminette ----
echo "=== norminette (parsing files + shared header) ==="
if ! command -v norminette > /dev/null 2>&1; then
	echo "  ${YEL}norminette not installed, skipping${OFF}"
else
	nerr=$(norminette include/minirt.h src/parsing 2>&1 | grep -c "Error!")
	if [ "$nerr" -eq 0 ]; then
		echo "  ${GRN}src/parsing/ and include/minirt.h are norm-clean${OFF}"
		ok
	else
		bad "$nerr file(s) with norm errors"
		norminette include/minirt.h src/parsing 2>&1 | grep -A2 "Error!" \
			| head -20
	fi
fi
echo

# --------------------------------------------------------------- result ----
echo "=============================================="
if [ $FAIL -eq 0 ]; then
	printf "  %sALL %d CHECKS PASSED%s\n" "$GRN" "$PASS" "$OFF"
else
	printf "  %s%d FAILED%s, %d passed\n" "$RED" "$FAIL" "$OFF" "$PASS"
fi
echo "=============================================="
exit $(( FAIL != 0 ))

#!/bin/bash
# =============================================================================
#  miniRT - parsing test suite        TEST PROGRAM, not part of the submission
#
#  bash tests/run_tests.sh          unit tests + every scene + argument cases
#  bash tests/run_tests.sh -v       also print what each valid scene parsed to
#  bash tests/run_tests.sh -l       also run valgrind on every case
#
#  Compiles ONLY your parsing files plus libft. No MiniLibX, no rendering,
#  no main.c - so this stays green while the rendering half is unfinished.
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

ok()  { PASS=$((PASS+1)); }
bad() { FAIL=$((FAIL+1)); printf "  %sFAIL%s %s\n" "$RED" "$OFF" "$1"; }

# ----------------------------------------------------- locate the sources --
# Your parsing files, by name. Adjust this list if you rename or move one.
PARSE_SRCS=""
for n in parsing_scene file_reader tokenizer dispatch parsing_elements \
	parsing_objects utils_objects parsing_values split_advanced ft_atod utils; do
	hit=$(find src -name "$n.c" 2>/dev/null | head -1)
	if [ -z "$hit" ]; then
		echo "${RED}cannot find src/**/$n.c${OFF}"; exit 1
	fi
	PARSE_SRCS="$PARSE_SRCS $hit"
done

# The parsing files need exactly one symbol from outside themselves + libft:
# normalize_vec, called by validate_scene. Prefer the real file.
VEC_REAL=$(grep -rl "void[[:space:]]*normalize_vec" src --include=*.c 2>/dev/null \
	| head -1)
VEC="tests/vec_stub.c"
VEC_NOTE="tests/vec_stub.c (stub - no usable vec_ops found)"
if [ -n "$VEC_REAL" ]; then
	# Use the real file only if it compiles cleanly on its own, so a broken
	# rendering-side file cannot stop the parsing suite from running.
	if cc -Wall -Wextra -Werror -Iinclude -c "$VEC_REAL" -o /dev/null 2>/dev/null
	then
		VEC="$VEC_REAL"
		VEC_NOTE="$VEC_REAL (the real one)"
	else
		VEC_NOTE="tests/vec_stub.c (stub - $VEC_REAL does not compile clean)"
	fi
fi

LIBFT_DIR=$(dirname "$(find . -name libft.h -not -path './tests/*' | head -1)")
[ -z "$LIBFT_DIR" ] && { echo "${RED}libft not found${OFF}"; exit 1; }

# ---------------------------------------------------------------- build ----
echo "=== building ==="
if ! make -C "$LIBFT_DIR" > /tmp/libft_build.log 2>&1; then
	echo "${RED}libft failed to build:${OFF}"; tail -5 /tmp/libft_build.log; exit 1
fi
LIBFT_A=$(ls "$LIBFT_DIR"/*.a 2>/dev/null | head -1)
[ -z "$LIBFT_A" ] && { echo "${RED}no .a in $LIBFT_DIR${OFF}"; exit 1; }

INC="-Iinclude -I$LIBFT_DIR"
cc -Wall -Wextra -Werror $INC -o "$BIN" \
	tests/parse_main.c $PARSE_SRCS "$VEC" "$LIBFT_A" -lm || {
	echo "${RED}parse test binary failed to build${OFF}"; exit 1; }
cc -Wall -Wextra -Werror $INC -o "$UNIT" \
	tests/unit_main.c tests/unit_atod.c tests/unit_values.c \
	$PARSE_SRCS "$VEC" "$LIBFT_A" -lm || {
	echo "${RED}unit test binary failed to build${OFF}"; exit 1; }
echo "built clean with -Wall -Wextra -Werror"
echo "  parsing : 11 files + $LIBFT_A"
echo "  vec     : $VEC_NOTE"
echo

# ----------------------------------------------------------- unit tests ----
"$UNIT" || FAIL=$((FAIL+1))
echo

# --------------------------------------------------------- valid scenes ----
echo "=== valid scenes (expect exit 0, empty stderr) ==="
for f in scenes/*.rt; do
	err=$("$BIN" "$f" 2>&1 >/dev/null); code=$?
	if [ $code -ne 0 ]; then
		bad "$(basename "$f") exited $code: $err"
	elif [ -n "$err" ]; then
		bad "$(basename "$f") wrote to stderr: $err"
	else
		ok
		[ $VERBOSE -eq 1 ] && { echo "--- $(basename "$f")"; "$BIN" "$f"; }
	fi
done
echo "  $(ls scenes/*.rt | wc -l) valid scenes checked"
echo

# ------------------------------------------------------- invalid scenes ----
echo "=== invalid scenes (expect exit 1, stderr starting with Error) ==="
for f in bad_scenes/*.rt; do
	err=$("$BIN" "$f" 2>&1 >/dev/null); code=$?
	first=$(printf '%s' "$err" | head -1)
	if [ $code -eq 0 ]; then
		bad "$(basename "$f") was ACCEPTED but should be rejected"
	elif [ "$first" != "Error" ]; then
		bad "$(basename "$f") stderr line 1 is '$first', expected 'Error'"
	else
		ok
		[ $VERBOSE -eq 1 ] && printf "  %-20s %s\n" "$(basename "$f")" \
			"$(printf '%s' "$err" | sed -n 2p)"
	fi
done
echo "  $(ls bad_scenes/*.rt | wc -l) invalid scenes checked"
echo

# -------------------------------------------------------- argument cases ---
echo "=== argument handling ==="
check_arg() {
	desc="$1"; want="$2"; shift 2
	"$BIN" "$@" >/dev/null 2>&1; got=$?
	if [ "$got" -ne "$want" ]; then bad "$desc: exit $got, expected $want"
	else ok; fi
}
check_arg "no argument"         1
check_arg "two arguments"       1 scenes/minimal.rt scenes/minimal.rt
check_arg "wrong extension"     1 scenes/minimal.txt
check_arg "bare .rt name"       1 .rt
check_arg "nonexistent file"    1 definitely_not_here.rt
check_arg "a directory"         1 scenes
check_arg "valid scene"         0 scenes/minimal.rt
echo "  argument cases done"
echo

# ------------------------------------------------------------ leak check ---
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
				printf '%s\n' "$out" | grep -E "lost|Invalid" | head -3
			else
				ok
			fi
		done
		echo "  valgrind done"
	fi
	echo
fi

# ------------------------------------------------------------ norminette ---
echo "=== norminette (parsing files + headers) ==="
if ! command -v norminette > /dev/null 2>&1; then
	echo "  ${YEL}norminette not installed, skipping${OFF}"
else
	nerr=$(norminette include $PARSE_SRCS 2>&1 | grep -c "Error!")
	if [ "$nerr" -eq 0 ]; then
		echo "  ${GRN}norm-clean${OFF}"; ok
	else
		bad "$nerr file(s) with norm errors"
		norminette include $PARSE_SRCS 2>&1 | grep -B1 "^Error:" | head -24
	fi
fi
echo

# ---------------------------------------------------------------- result ---
echo "=============================================="
if [ $FAIL -eq 0 ]; then
	printf "  %sALL %d CHECKS PASSED%s\n" "$GRN" "$PASS" "$OFF"
else
	printf "  %s%d FAILED%s, %d passed\n" "$RED" "$FAIL" "$OFF" "$PASS"
fi
echo "=============================================="
exit $(( FAIL != 0 ))

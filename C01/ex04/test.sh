#!/bin/bash
# Tests for ex04. Run from ex04/:  ./test.sh

cd "$(dirname "$0")" || exit 1
make -s || exit 1

DIR=$(mktemp -d)
PASS=0
FAIL=0

check() { # name expected actual
	if [ "$2" = "$3" ]; then
		PASS=$((PASS + 1)); echo "PASS  $1"
	else
		FAIL=$((FAIL + 1)); echo "FAIL  $1"; echo "      expected [$2]"; echo "      got      [$3]"
	fi
}

# run: content s1 s2 -> prints the .replace file
run() {
	printf '%b' "$1" > "$DIR/in.txt"
	rm -f "$DIR/in.txt.replace"
	./replace "$DIR/in.txt" "$2" "$3" && cat "$DIR/in.txt.replace"
}

check "simple replace"              "hello there"         "$(run 'hello world' 'world' 'there')"
check "every occurrence"            "b b b"               "$(run 'a a a' 'a' 'b')"
check "s2 longer than s1"           "xyyxyy"              "$(run 'xyxy' 'y' 'yy')"
check "s2 contains s1 (no loop)"    "aaaa"                "$(run 'aa' 'a' 'aa')"
check "empty s2 deletes s1"         "hllo"                "$(run 'hello' 'e' '')"
check "multi-char s1"               "I like tea, tea!"    "$(run 'I like coffee, coffee!' 'coffee' 'tea')"
check "no match leaves file as is"  "nothing here"        "$(run 'nothing here' 'zzz' 'y')"
check "overlapping: aaa / aa"       "ba"                  "$(run 'aaa' 'aa' 'b')"
check "s1 across lines"             "one two"             "$(run 'one\ntwo' $'\n' ' ')"
check "spaces in s1 and s2"         "a-b-c"               "$(run 'a b c' ' ' '-')"

printf 'line1\nline2\n' > "$DIR/nl.txt"
./replace "$DIR/nl.txt" "line" "L"
check "trailing newline is kept"    "$(printf 'L1\nL2\n' | xxd -p)" "$(xxd -p < "$DIR/nl.txt.replace")"

: > "$DIR/empty.txt"
./replace "$DIR/empty.txt" "a" "b"
check "empty file -> empty output"  "0" "$(wc -c < "$DIR/empty.txt.replace")"

./replace "$DIR/in.txt" "a" >/dev/null 2>&1;          check "too few args -> exit 1"    "1" "$?"
./replace "$DIR/in.txt" "a" "b" "c" >/dev/null 2>&1;  check "too many args -> exit 1"   "1" "$?"
./replace "$DIR/in.txt" "" "b" >/dev/null 2>&1;       check "empty s1 -> exit 1"        "1" "$?"
./replace "$DIR/missing" "a" "b" >/dev/null 2>&1;     check "missing file -> exit 1"    "1" "$?"
./replace "$DIR" "a" "b" >/dev/null 2>&1;             check "directory as input -> exit 1" "1" "$?"
printf 'x' > "$DIR/noread.txt"; chmod 000 "$DIR/noread.txt"
./replace "$DIR/noread.txt" "a" "b" >/dev/null 2>&1;  check "unreadable file -> exit 1" "1" "$?"
mkdir "$DIR/ro"; printf 'x' > "$DIR/ro/f.txt"; chmod 555 "$DIR/ro"
./replace "$DIR/ro/f.txt" "x" "y" >/dev/null 2>&1;    check "cannot create output -> exit 1" "1" "$?"
chmod 755 "$DIR/ro"
printf 'abc' > "$DIR/full.txt"; ln -s /dev/full "$DIR/full.txt.replace"
./replace "$DIR/full.txt" "a" "b" >/dev/null 2>&1;    check "write error (disk full) -> exit 1" "1" "$?"

rm -rf "$DIR"
echo
echo "passed: $PASS  failed: $FAIL"
[ "$FAIL" -eq 0 ]

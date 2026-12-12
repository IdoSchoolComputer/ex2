"""Differential tester for homework4.c.

Compiles homework4.c, then feeds the same stdin to your build and to the
reference a.exe and reports every case where the outputs differ.

Usage:  python test_homework4.py            (run all cases)
        python test_homework4.py -v         (show diffs in full)
        python test_homework4.py fib        (only cases whose name contains "fib")
"""
import difflib
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REFERENCE = os.path.join(HERE, "a.exe")
MINE = os.path.join(tempfile.gettempdir(), "hw4_under_test.exe")
EXIT = "8\n"


def menu(*steps):
    """Build stdin: each step is (menu choice, extra input), then Exit."""
    return "".join("%s\n%s" % (c, i) for c, i in steps) + EXIT


# (name, stdin). Every case ends with Exit so the program terminates.
CASES = [
    # ---- menu ----
    ("menu/exit", EXIT),
    ("menu/invalid-number", "9\n0\n-1\n100\n" + EXIT),
    ("menu/non-numeric", "abc\n" + EXIT),
    ("menu/float", "1.5\n" + EXIT),
    ("menu/empty-line-then-exit", "\n" + EXIT),
    ("menu/eof", ""),
    # ---- 1 calculator ----
    ("calc/mul-neg", menu(("1", "12.5\n*\n-4\n"))),
    ("calc/add", menu(("1", "1\n+\n2\n"))),
    ("calc/sub", menu(("1", "1\n-\n2.5\n"))),
    ("calc/div", menu(("1", "10\n/\n4\n"))),
    ("calc/div-zero", menu(("1", "10\n/\n0\n"))),
    ("calc/div-neg-zero", menu(("1", "10\n/\n-0\n"))),
    ("calc/zero-div-nonzero", menu(("1", "0\n/\n5\n"))),
    ("calc/bad-op", menu(("1", "5\n%\n2\n"))),
    ("calc/bad-op-letter", menu(("1", "5\nx\n2\n"))),
    ("calc/bad-first", menu(("1", "abc\n"))),
    ("calc/bad-second", menu(("1", "5\n+\nabc\n"))),
    ("calc/rounding", menu(("1", "1\n/\n3\n"))),
    ("calc/rounding-half", menu(("1", "0.005\n+\n0\n"))),
    ("calc/negative-zero-result", menu(("1", "-0.001\n+\n0\n"))),
    ("calc/large", menu(("1", "1e300\n*\n1e300\n"))),
    ("calc/eof-mid", "1\n5\n"),
    # ---- 2 fibonacci ----
    ("fib/0", menu(("2", "0\n"))),
    ("fib/1", menu(("2", "1\n"))),
    ("fib/2", menu(("2", "2\n"))),
    ("fib/3", menu(("2", "3\n"))),
    ("fib/10", menu(("2", "10\n"))),
    ("fib/92", menu(("2", "92\n"))),
    ("fib/93", menu(("2", "93\n"))),
    ("fib/94", menu(("2", "94\n"))),
    ("fib/-1", menu(("2", "-1\n"))),
    ("fib/non-numeric", menu(("2", "abc\n"))),
    ("fib/empty", menu(("2", "\n"))),
    ("fib/all-indices", "".join("2\n%d\n" % n for n in range(0, 94)) + EXIT),
    # ---- 3 multiplication table ----
    ("mult/basic", menu(("3", ""))),
    ("mult/twice", menu(("3", ""), ("3", ""))),
    # ---- 4 ID check ----
    ("id/12345678", menu(("4", "12345678\n"))),
    ("id/zeros", menu(("4", "00000000\n"))),
    ("id/leading-zeros", menu(("4", "00000001\n"))),
    ("id/all-nines", menu(("4", "99999999\n"))),
    ("id/sum-multiple-of-10", menu(("4", "00000055\n"))),
    ("id/too-short", menu(("4", "1234567\n"))),
    ("id/too-long", menu(("4", "123456789\n"))),
    ("id/letters", menu(("4", "1234abcd\n"))),
    ("id/then-valid", menu(("4", "123\n"), ("4", "12345678\n"))),
    # ---- 5 digits sum ----
    ("dsum/99579", menu(("5", "99579\n"))),
    ("dsum/0", menu(("5", "0\n"))),
    ("dsum/single-digit", menu(("5", "7\n"))),
    ("dsum/9", menu(("5", "9\n"))),
    ("dsum/10", menu(("5", "10\n"))),
    ("dsum/leading-zeros", menu(("5", "000123\n"))),
    ("dsum/only-zeros", menu(("5", "0000\n"))),
    ("dsum/negative", menu(("5", "-5\n"))),
    ("dsum/total-over-99", menu(("5", "9" * 12 + "\n"))),
    # ---- 6 numbers list ----
    ("list/example", menu(("6", "10 4 15 8 2 0\n"))),
    ("list/all-skipped", menu(("6", "5 10 -1\n"))),
    ("list/immediate-zero", menu(("6", "0\n"))),
    ("list/immediate-negative", menu(("6", "-3\n"))),
    ("list/single", menu(("6", "7\n0\n"))),
    ("list/one-per-line", menu(("6", "1\n2\n3\n0\n"))),
    ("list/avg-exact", menu(("6", "2 4 0\n"))),
    ("list/max-first", menu(("6", "9 1 2 0\n"))),
    ("list/neg-stops-early", menu(("6", "1 2 -1 3 4\n0\n"))),
    ("list/multiples-of-5-neg", menu(("6", "-5\n"))),
    ("list/zero-is-multiple-of-5", menu(("6", "3 0 4\n"))),
    ("list/large-values", menu(("6", "2000000000 2000000000 2000000000 0\n"))),
    ("list/long-long", menu(("6", "9000000000000000000 1 0\n"))),
    ("list/avg-rounding", menu(("6", "1 1 2 0\n"))),
    ("list/eof-no-terminator", "6\n1 2 3\n"),
    # ---- 7 seven boom ----
    ("boom/lose-at-7", menu(("7", "1\n3\n5\n7\n"))),
    ("boom/lose-at-first", menu(("7", "2\n"))),
    ("boom/lose-says-b-for-plain", menu(("7", "1\n3\n5\nb\n"))),
    ("boom/uppercase-B", menu(("7", "1\n3\n5\nB\n"))),
    ("boom/b-at-first", menu(("7", "b\n"))),
    ("boom/zero", menu(("7", "0\n"))),
    ("boom/negative", menu(("7", "-1\n"))),
    ("boom/repeat-number", menu(("7", "1\n1\n"))),
    ("boom/skips-ahead", menu(("7", "1\n5\n"))),
    ("boom/then-menu-works", menu(("7", "5\n"), ("1", "1\n+\n1\n"))),
]


def boom_expected(n):
    return "b" if n % 7 == 0 or "7" in str(n) else str(n)


def full_game(case_letter="b"):
    """Perfect game 1..100. User plays odd numbers, computer plays even."""
    return "".join(boom_expected(n) + "\n" for n in range(1, 101, 2))


CASES.append(("boom/win-all-correct", menu(("7", full_game()))))
CASES.append(("boom/win-uppercase-B", menu(("7", full_game().replace("b", "B")))))


def lose_at(n):
    """Play correctly up to user turn n (odd), then answer wrongly."""
    ans = [boom_expected(k) for k in range(1, n, 2)]
    return "".join(a + "\n" for a in ans) + "0\n"


for n in (13, 15, 17, 21, 27, 35, 69, 71, 99):
    CASES.append(("boom/lose-at-%d" % n, menu(("7", lose_at(n)))))


def run(exe, stdin):
    try:
        p = subprocess.run([exe], input=stdin.encode(), capture_output=True, timeout=2)
        return p.stdout.decode(errors="replace").replace("\r\n", "\n"), p.returncode
    except subprocess.TimeoutExpired:
        return "<TIMEOUT: likely infinite loop>", -1


def main():
    verbose = "-v" in sys.argv
    filters = [a for a in sys.argv[1:] if not a.startswith("-")]

    build = subprocess.run(
        ["gcc", "-std=c99", "-Wall", "-Wextra", "-Wpedantic", os.path.join(HERE, "homework4.c"), "-o", MINE],
        capture_output=True, text=True)
    if build.returncode != 0:
        print(build.stderr)
        sys.exit("COMPILE FAILED")
    warnings = build.stderr.count("warning:")
    print("Compiled with %d warning(s) under -std=c99 -Wall -Wextra -Wpedantic\n" % warnings)
    if warnings and verbose:
        print(build.stderr)

    passed, failed = 0, []
    for name, stdin in CASES:
        if filters and not any(f in name for f in filters):
            continue
        want, want_rc = run(REFERENCE, stdin)
        got, got_rc = run(MINE, stdin)
        if want == got and want_rc == got_rc:
            passed += 1
            continue
        failed.append(name)
        print("FAIL %-32s input=%r" % (name, stdin if len(stdin) < 80 else stdin[:77] + "..."))
        diff = list(difflib.unified_diff(want.splitlines(), got.splitlines(),
                                         "expected(a.exe)", "yours", lineterm="", n=1))
        limit = None if verbose else 14
        for line in diff[:limit]:
            print("    " + line[:160])
        if limit and len(diff) > limit:
            print("    ... (%d more diff lines, use -v)" % (len(diff) - limit))
        if want_rc != got_rc:
            print("    exit code: expected %s, got %s" % (want_rc, got_rc))
        print()

    print("%d passed, %d failed" % (passed, len(failed)))
    if failed:
        print("Failed: " + ", ".join(failed))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()

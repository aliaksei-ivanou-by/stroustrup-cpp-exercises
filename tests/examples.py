"""Small, bounded inputs for selected exercises. Never use the source tree as cwd."""
import itertools
from pathlib import Path
import re
import statistics
import subprocess
import sys
import tempfile


def check(ok, detail):
    if not ok:
        raise AssertionError(detail)


def run(data="", status=0):
    result = subprocess.run([executable], input=data, text=True, capture_output=True,
                            timeout=5, cwd=folder)
    check(result.returncode == status and "Sanitizer" not in result.stderr
          and "runtime error:" not in result.stderr, result)
    return result.stdout.strip()


def exercise():
    if name == "02_01":
        check(run() == "Hello, programming!\nHere we go!", name)
    elif name == "03_02":
        check("1.60934 km" in run("1"), name)
        run("invalid", 1)
    elif name in ("03_04", "03_05"):
        check("Number division val1 and val2 = 4" in run("12 3"), name)
        run("12 0", 1)
        run("12", 1)
    elif name == "03_06":
        for values in itertools.permutations([3, -2, 1]):
            check(run(" ".join(map(str, values))).endswith("-2, 1, 3."), values)
        check(run("4 4 4").endswith("4, 4, 4."), name)
    elif name == "03_08":
        check("odd number" in run("-3") and "even number" in run("0"), name)
    elif name == "04_13":
        primes = [n for n in range(2, 101) if all(n % d for d in range(2, n))]
        check(list(map(int, run().split())) == primes, name)
    elif name == "04_14":
        for limit, expected in [(0, ""), (1, ""), (2, "2"), (11, "2 3 5 7 11")]:
            check(run(str(limit)).split(":", 1)[1].strip() == expected, limit)
        run("-1", 1)
    elif name == "08_00_01_use":
        check(run().split() == ["7", "99"], name)
    elif name == "09_00_01":
        text = run()
        check("(1963,5,20)" in text and "invalid date" in text, text)
    elif name == "11_02":
        run(status=1)
        Path(folder, "Task_11_02.cpp").write_text("skip\ncout\nskip\ncout again\n")
        check(run().splitlines() == ["2cout", "4cout again"], name)
    elif name == "17_02":
        sizes = re.findall(r"= (\d+)", run())
        check(len(sizes) == 6 and sizes[::2] == sizes[1::2], sizes)
    elif name == "17_08":
        check(run("abc!ignored") == "abc" and run("abc") == "abc", name)
    elif name.startswith("18_08_"):
        text = run("abba abc\n")
        check("'abba' is a palindrom" in text and "'abc' is not a palindrom" in text
              and "Reverse string is 'cba'" in text, text)
    elif name == "18_10_1":
        check("String cut off" in run("1234567890123\n"), name)
        check("not a palindrom" in run("abc"), name)
    elif name == "18_10_2":
        text = run("x" * 2048 + "\nabc\n")
        check(text.splitlines() == ["x" * 2048 + " is a palindrome", "abc is not a palindrome"], name)
    elif name == "19_16":
        sizes = re.findall(r"\d+", run())
        check(len(sizes) == 2 and sizes[0] == sizes[1], sizes)
    elif name == "24_00_02":
        # The exercise prints non-ASCII bytes for narrow character conversions.
        result = subprocess.run([executable], capture_output=True, timeout=5, cwd=folder)
        check(result.returncode == 0 and b"4611686018427387904" in result.stdout, result)
    elif name == "25_00_04":
        check(list(map(int, run().split())) == list(range(160)), name)
    elif name == "27_00_01_cat":
        check(run() == "student@example.org", name)
    elif name == "27_00_02_my_strcpy":
        check(run() == "ch1: abcdef, ch2: abcdef", name)
    elif name == "27_00_04_print_char":
        check(run().splitlines()[:2] == ["Hello, World!"] * 2, name)
    elif name == "27_01":
        text = run()
        check('length of "abc" is 3' in text and 'ch3 is "abc"' in text, text)
    elif name == "27_14":
        data, *lines = run().splitlines()
        values = list(map(int, data.split()))
        expected = [min(values), max(values), statistics.mean(values), statistics.median(values)]
        check([float(line.split(":")[1]) for line in lines] == expected, lines)
    elif name == "27_15_16":
        text = run()
        check("radius = 3" in text and "width = 5, height = 10" in text, text)
    else:
        raise ValueError(name)


if __name__ == "__main__":
    _, name, executable = sys.argv
    with tempfile.TemporaryDirectory() as folder:
        exercise()

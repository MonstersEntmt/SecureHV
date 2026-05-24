import os
import sys

if len(sys.argv) < 4:
    sys.stderr.write(
        "Missing one or more arguments. syntax: python3 Progress.py <count filepath> <total count> <message>\n"
    )
    exit(1)

count_file = sys.argv[1]
total = int(sys.argv[2])
msg = sys.argv[3]

with open(count_file, "a+") as f:
    if os.name == "posix":
        import fcntl

        fcntl.flock(f, fcntl.LOCK_EX)

    f.seek(0)
    content = f.read().strip()
    n = int(content) if content else 0

    n += 1

    f.seek(0)
    f.truncate()
    f.write(str(n))
    f.flush()

    os.fsync(f.fileno())
    sys.stdout.write(f"[{n}/{total}] {msg}\n")

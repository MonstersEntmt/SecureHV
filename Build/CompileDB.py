import sys
from pathlib import Path
import os
import json
import argparse

argparser = argparse.ArgumentParser()
argparser.add_argument("--wsl", action="store_true", default=False)
args = argparser.parse_args()


def to_wsl_root_path(path: str) -> str:
    return (
        f"\\\\wsl.localhost\\{os.getenv("WSL_DISTRO_NAME")}\\{path.replace("/", "\\")}"
    )


def convert_path_wsl(path: str) -> str:
    # Very overly simple drive letter detection...
    path = os.path.realpath(path)
    if not path.startswith("/mnt/"):  # Not default wsl mounted path
        return to_wsl_root_path(path)
    parts = [part for part in path.split("/") if len(part) > 0]
    if len(parts) == 1:  # /mnt/ itself???
        return to_wsl_root_path(path)
    if len(parts[1]) != 1:  # For sure not a lettered drive path
        return to_wsl_root_path(path)
    letter = parts[1]
    return f"{letter.upper()}:\\{path.removeprefix(f"/mnt/{letter}/").replace("/", "\\")}"


allowed_extensions = {"c", "cpp"}#, "asm"}

coallescedLines: list[str] = []
curLine = ""
for line in sys.stdin.readlines():
    line = line.strip()
    if line.endswith("\\"):
        curLine += line.removesuffix("\\")
        continue
    coallescedLines.append(curLine + line)
    curLine = ""
if curLine:
    coallescedLines.append(curLine)

files: dict[str, str] = {}
for line in coallescedLines:
    if line.startswith("mkdir") or line.startswith("./Build/Progress.sh"):
        continue

    lineFiles = []
    for part in line.split():
        if "." not in part:
            continue
        filename, extension = part.rsplit(".", maxsplit=1)
        if extension in allowed_extensions:
            lineFiles.append(part)

    for file in lineFiles:
        if file not in files:
            files[file] = line

entries = []
for file, command in files.items():
    dir = str(Path.cwd())
    file = str(Path.cwd() / file)
    if args.wsl:
        dir = convert_path_wsl(dir)
        file = convert_path_wsl(file)
    entries.append(
        {
            "command": command,
            "directory": dir,
            "file": file,
        }
    )
print(json.dumps(entries, indent=4))

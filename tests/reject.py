"""Require a diagnostic specific to the deliberately ill-formed expression."""
import os
import re
import subprocess
import sys

cmake, directory, config, target = sys.argv[1:]
diagnostics = {
    "task_03_03": "expected unqualified-id|expected.*identifier|C2628|C2632|C2059",
    "task_05_00_01": "too few arguments|no matching function|C2660",
    "task_14_02": "deleted|C2280",
    "task_14_03": "protected|C2248",
    "task_25_17_array_ref": "cannot convert|no matching function|construct_at|C2664",
}
command = [cmake, "--build", directory, "--target", target]
if config:
    command.extend(["--config", config])
result = subprocess.run(command, env=dict(os.environ, LC_ALL="C"), stdout=subprocess.PIPE,
                        stderr=subprocess.STDOUT, text=True, errors="replace", timeout=80)
if result.returncode == 0:
    sys.exit(f"{target} unexpectedly compiled")
if not re.search(diagnostics[target], result.stdout, re.I):
    sys.exit(f"Unexpected build failure for {target}\n{result.stdout}")

"""Build the C99 implementation and link a C++11 caller in each configuration."""

from concurrent.futures import ThreadPoolExecutor
from itertools import product
import os
from pathlib import Path
import shlex
import subprocess
import tempfile


def check(config, consumer="tests/images_cpp.cpp"):
    flags = ["-Wall", "-Wextra", "-Wpedantic", "-Werror"]
    flags.extend("-DW95_NO_" + name for name in config)
    cc = shlex.split(os.environ.get("CC", "cc"))
    cxx = shlex.split(os.environ.get("CXX", "c++"))
    with tempfile.TemporaryDirectory() as work:
        obj = Path(work) / "w95.o"
        exe = Path(work) / "images"
        subprocess.run([*cc, "-std=c99", *flags, "-DW95_IMPLEMENTATION",
                        "-x", "c", "-c", "w95.h", "-o", obj], check=True)
        subprocess.run([*cxx, "-std=c++11", *flags, consumer,
                        obj, "-lm", "-o", exe], check=True)
        subprocess.run([exe], check=True)


if __name__ == "__main__":
    names = ["PNG_DECODE", "PNG_ENCODE", "JPEG_DECODE", "JPEG_ENCODE", "IMAGE_FILES"]
    configs = [[k for k, off in zip(names, mask) if off] for mask in product([0, 1], repeat=5)]
    configs.append(["IMAGES"])
    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(check, configs))
    print(f"Passed {len(configs)} C99 / C++11 image configurations.")

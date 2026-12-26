"""Check independent subsystem switches with the ordinary C99 and C++11 build."""

from concurrent.futures import ThreadPoolExecutor
from itertools import product
import sys

sys.dont_write_bytecode = True
from image_config import check


def check_optional(config):
    check(config, "tests/optional.cpp")


if __name__ == "__main__":
    names = ["NODES", "RESAMPLE", "IMAGES", "SCENE3"]
    configs = [[k for k, off in zip(names, mask) if off] for mask in product([0, 1], repeat=len(names))]
    configs.extend([["GEOMETRY_IMPORT"], ["TRUETYPE"], ["EMBEDDED_FONTS"], ["EMBEDDED_FONTS", "IMAGES"],
                    ["TRUETYPE", "IMAGES", "NODES", "RESAMPLE", "SCENE3"]])
    configs.extend([["APPLICATION"], ["STUDIO"], ["ANALYSIS"], ["SIMD"],
                    ["TRUETYPE", "IMAGES", "NODES", "SCENE3", "RESAMPLE", "APPLICATION", "STUDIO", "ANALYSIS"]])
    with ThreadPoolExecutor(max_workers=2) as pool:
        list(pool.map(check_optional, configs))
    print(f"Passed {len(configs)} C99 / C++11 optional configurations.")

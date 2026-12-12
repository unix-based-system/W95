"""Cross-check W95 against Pillow. Run with the image-tool executable and optional files."""

from math import log10
from pathlib import Path
import subprocess
import sys
import tempfile

from PIL import Image, ImageChops, ImageStat


def samples(folder):
    width, height = 63, 41
    rgb = Image.new("RGB", (width, height))
    rgb.putdata([(x * 4, y * 6, 2 * (x + y)) for y in range(height) for x in range(width)])
    gray = rgb.convert("L")
    alpha = rgb.getchannel("R")
    palette = Image.frombytes("P", rgb.size, bytes(p // 16 for p in alpha.getdata()))
    palette.putpalette([v for i in range(16) for v in (16 * i, 255 - 16 * i, 80)])
    wide = Image.frombytes("I;16", rgb.size, b"".join((i * 25).to_bytes(2, "little") for i in range(width * height)))

    for name, image, opts in [
        ("one", Image.new("RGB", (1, 1), (255, 7, 120)), {}),
        ("mono", gray.point(lambda v: 255 if v >= 120 else 0, "1"), {}),
        ("gray", gray, {}),
        ("gray16", wide, {}),
        ("alpha", Image.merge("LA", (gray, alpha)), {}),
        ("palette", palette, {"bits": 4, "transparency": bytes(range(0, 256, 16))}),
        ("key", rgb, {"transparency": (0, 0, 0)}),
        ("rgba", Image.merge("RGBA", (*rgb.split(), alpha)), {}),
    ]:
        path = folder / f"{name}.bin"
        image.save(path, format="PNG", **opts)
        yield path

    for name, image, opts in [
        ("grayscale", gray, {}),
        ("full", rgb, {"subsampling": 0, "optimize": True}),
        ("horizontal", rgb, {"subsampling": 1}),
        ("quarter", rgb, {"subsampling": 2}),
        ("progressive", rgb, {"progressive": True, "restart_marker_rows": 1}),
        ("restart", rgb, {"restart_marker_blocks": 2}),
        ("cmyk", rgb.convert("CMYK"), {}),
    ]:
        path = folder / f"{name}.bin"
        image.save(path, format="JPEG", quality=92, **opts)
        if name in ("progressive", "restart") and b"\xff\xdd" not in path.read_bytes():
            print("Pillow omitted restart markers. Install Pillow >= 10.2 for restart coverage.")
        yield path


def psnr(a, b):
    diff = ImageChops.difference(a.convert("RGB"), b.convert("RGB"))
    error = sum(ImageStat.Stat(diff).sum2) / (3 * a.width * a.height)
    return 10 * log10(255 ** 2 / error) if error else float("inf")


def check(tool, folder, path, generated):
    png = folder / "result.png"
    jpeg = folder / "result.jpg"
    subprocess.run([tool, path, png, "png"], check=True)
    subprocess.run([tool, path, jpeg, "jpeg"], check=True)

    with Image.open(path) as src, Image.open(png) as decoded, Image.open(jpeg) as encoded:
        assert src.size == decoded.size == encoded.size, path
        assert decoded.format == "PNG" and encoded.format == "JPEG", path
        assert "progressive" not in encoded.info, path

        if src.format == "JPEG":
            assert psnr(src, decoded) >= 44, path
        elif src.mode in ("I", "I;16"):
            assert list(src.getdata()) == list(decoded.getdata()), path
        else:
            assert src.convert("RGBA").tobytes() == decoded.convert("RGBA").tobytes(), path

        if decoded.mode in ("I", "I;16"):
            reference = Image.frombytes("L", decoded.size, bytes(v >> 8 for v in decoded.getdata()))
        else:
            reference = Image.alpha_composite(Image.new("RGBA", decoded.size, "white"), decoded.convert("RGBA"))
        quality = psnr(reference, encoded)
        assert quality >= (27 if generated else 10), (path, quality)
        print(f"{path.name} passed, JPEG PSNR {quality:.2f} dB")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        folder = Path(work)
        for source in samples(folder):
            check(sys.argv[1], folder, source, True)
        for user_file in sys.argv[2:]:
            check(sys.argv[1], folder, Path(user_file), False)

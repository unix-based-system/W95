"""Exercise the published demo with Chrome, ChromeDriver, and Selenium."""

import base64
import os
import re
import shutil
import sys
import tempfile
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from threading import Thread

from selenium import webdriver
from selenium.webdriver.chrome.service import Service
from selenium.webdriver.common.action_chains import ActionChains
from selenium.webdriver.common.by import By
from selenium.webdriver.common.keys import Keys
from selenium.webdriver.support.ui import WebDriverWait


def check_demo(browser, url):
    browser.get(url)
    wait = WebDriverWait(browser, 30)
    panel = browser.find_element(By.ID, "panel")
    wait.until(lambda _: not panel.is_displayed(), "The desktop did not open")

    browser.set_window_size(912, 703)
    wait.until(lambda driver: driver.execute_script("""
        const c = document.querySelector("canvas");
        return c.width === innerWidth && c.height === innerHeight;
    """), "The desktop did not resize with the browser")

    # Read the menu bar in the same animation frame in which the demo draws.
    colors, error = browser.execute_async_script("""
        const done = arguments[0];
        requestAnimationFrame(() => {
            const gl = document.querySelector("canvas").getContext("webgl2");
            const pixels = new Uint8Array(128 * 22 * 4);
            gl.readPixels(0, gl.drawingBufferHeight - 22, 128, 22,
                          gl.RGBA, gl.UNSIGNED_BYTE, pixels);
            done([new Set(new Uint32Array(pixels.buffer)).size, gl.getError()]);
        });
    """)
    assert colors > 4 and error == 0, f"Unexpected menu pixels or WebGL error: {colors}, {error}"

    def settle():
        browser.execute_async_script("""
            const done = arguments[0];
            requestAnimationFrame(() => requestAnimationFrame(() => done(true)));
        """)

    def click(x, y):
        # Give the WebGL loop a frame for each pointer edge, including the
        # first press on a menu that opened in the preceding frame.
        actions = ActionChains(browser)
        actions.w3c_actions.pointer_action.move_to_location(x, y)
        actions.click_and_hold().perform()
        settle()
        ActionChains(browser).release().perform()
        settle()

    def open_picker(element, x, y):
        # Intercept the system chooser, then let WebDriver make the selection.
        picker = browser.find_element(By.ID, element)
        browser.execute_script("""
            const input = arguments[0];
            input.addEventListener("click", event => {
                event.preventDefault();
                input.dataset.opened = String(navigator.userActivation.isActive);
            }, {once: true});
        """, picker)
        click(x, y)
        wait.until(lambda _: picker.get_attribute("data-opened") == "true",
                   f"{element} did not request a file during user activation")
        return picker

    # Open File with the pointer and activate its Exit mnemonic with the keyboard.
    click(16, 10)
    ActionChains(browser).send_keys("x").perform()
    wait.until(lambda _: panel.is_displayed() and "has closed" in panel.text,
               "The File menu did not respond to pointer and keyboard input")

    browser.find_element(By.ID, "restart").click()
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed(),
               "Restart did not reopen the desktop")

    # Both the original and the PNG decoded in WebAssembly contain a yellow sun.
    browser.get(url + "?images")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    wait.until(lambda driver: preview_color(driver, [255, 236, 155]), "Missing demo image")

    # Chrome produces independent fixtures outside the directory served by HTTP.
    picker = open_picker("image-file", 372, 39)

    with tempfile.TemporaryDirectory() as work:
        for fmt, color in [("png", [220, 30, 180]), ("jpeg", [45, 205, 75])]:
            encoded = browser.execute_script("""
                const canvas = document.createElement("canvas");
                canvas.width = canvas.height = 16;
                const ctx = canvas.getContext("2d");
                ctx.fillStyle = "rgb(" + arguments[1].join(",") + ")";
                ctx.fillRect(0, 0, 16, 16);
                return canvas.toDataURL("image/" + arguments[0]);
            """, fmt, color)
            assert encoded.startswith(f"data:image/{fmt};base64,")
            path = Path(work) / f"local image.{fmt}"
            path.write_bytes(base64.b64decode(encoded.split(",", 1)[1]))
            picker.send_keys(str(path))
            wait.until(lambda driver: preview_color(driver, color), f"Missing {fmt} preview")

            if fmt == "png":
                invalid = Path(work) / "truncated.jpg"
                invalid.write_bytes(b"\xff\xd8")
                picker.send_keys(str(invalid))
                assert preview_color(browser, color), "Invalid JPEG discarded the previous image"

    browser.set_window_size(1100, 860)

    def surface(left=350, bottom=445, width=190, height=140):
        # Read only the preview area, excluding controls and metrics.
        return browser.execute_async_script("""
            const [left, bottom, width, height, done] = arguments;
            requestAnimationFrame(() => requestAnimationFrame(() => {
                const gl = document.querySelector("canvas").getContext("webgl2");
                const pixels = new Uint8Array(width * height * 4);
                gl.readPixels(left, gl.drawingBufferHeight - bottom, width, height,
                              gl.RGBA, gl.UNSIGNED_BYTE, pixels);
                const colors = new Set(new Uint32Array(pixels.buffer));
                done([colors.size, gl.getError()]);
            }));
        """, left, bottom, width, height)

    browser.get(url + "?fonts")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    cx, cy = browser.execute_script("return [innerWidth >> 1, innerHeight >> 1]")

    def glyph_colors(icon=False):
        area = (cx + 169, cy - 14, 64, 50) if icon else (cx - 95, cy + 56, 190, 60)
        colors, error = surface(*area)
        assert not error, f"WebGL error reading the font sample: {error}"
        return colors

    # Switch from antialiased W95 Symbols to the bitmap W95 face, then load
    # a local copy of the demo font. No host-installed fonts are needed.
    wait.until(lambda _: glyph_colors(icon=True) > 6, "Missing Upload icon")
    click(cx - 194, cy - 155)
    wait.until(lambda _: glyph_colors() > 32, "Missing antialiased font preview")
    click(cx - 60, cy - 125)
    click(cx - 60, cy - 103)
    wait.until(lambda _: 1 < glyph_colors() <= 32, "Missing bitmap font preview")
    picker = open_picker("font-file", cx + 164, cy - 125)
    with tempfile.TemporaryDirectory() as work:
        header = Path(__file__).resolve().parents[1] / "demos" / "demo_symbols.h"
        path = Path(work) / "Local symbols.ttf"
        data = re.findall(r"0x([0-9a-fA-F]{2})", header.read_text(encoding="utf-8"))
        path.write_bytes(bytes.fromhex("".join(data)))
        picker.send_keys(str(path))
        wait.until(lambda _: glyph_colors() > 32, "Local TrueType font did not render")

    for page, minimum in [("lab", 6), ("timeline", 6), ("volume", 80), ("report", 15)]:
        browser.get(url + "?" + page)
        wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
        wait.until(lambda _: surface(80, 505, 690, 350)[0] > minimum, f"Missing {page} example")
        assert not surface(80, 505, 690, 350)[1], f"WebGL error in {page}"

    browser.get(url + "?scene")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    wait.until(lambda driver: preview_color(driver, [192, 192, 192]))
    baseline, error = surface()
    assert baseline > 100 and not error, f"Missing surface: {baseline}, {error}"
    click(54, 10)
    ActionChains(browser).send_keys("k").perform()
    wait.until(lambda driver: preview_color(driver, [60, 65, 73]), "Theme did not change")
    before, error = surface()
    assert before > 100 and not error
    click(474, 168)
    wait.until(lambda _: abs(surface()[0] - before) > 30, "Camera projection did not change")

    # Observe the actual encoded download without writing a file on the build host.
    browser.execute_script("""
        HTMLAnchorElement.prototype.click = async function() {
            const response = await fetch(this.href);
            const image = await createImageBitmap(await response.blob());
            window.plotExport = [this.download, image.width, image.height];
            image.close();
        };
    """)
    for x, name in [(315, "w95-plot.png"), (393, "w95-plot.jpg")]:
        click(x, 140)
        wait.until(lambda driver: driver.execute_script("""
            const result = window.plotExport;
            return !!result && result[0] === arguments[0] &&
                   result[1] > 300 && result[1] < innerWidth && result[2] > 100;
        """, name), f"Missing plot download: {name}")

    browser.get(url + "?axes")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    wait.until(lambda _: surface()[0] > 100, "Missing axes example surface")

    def axes_delta():
        # Keep the first frame in the browser. Include axis labels but omit the
        # controls, pointer inspection text and continuously updating timings.
        changed, error = browser.execute_async_script("""
            const done = arguments[0];
            requestAnimationFrame(() => requestAnimationFrame(() => {
                const gl = document.querySelector("canvas").getContext("webgl2");
                const pixels = new Uint8Array(400 * 260 * 4);
                gl.readPixels(250, gl.drawingBufferHeight - 521, 400, 260,
                              gl.RGBA, gl.UNSIGNED_BYTE, pixels);
                const frame = new Uint32Array(pixels.buffer);
                if (!window.axesBaseline) window.axesBaseline = frame;
                let changed = 0;
                for (let i = 0; i < frame.length; ++i) {
                    if (frame[i] !== window.axesBaseline[i]) ++changed;
                }
                done([changed, gl.getError()]);
            }));
        """)
        assert not error, f"WebGL error reading axes: {error}"
        return changed

    axes_delta()
    click(275, 222)
    wait.until(lambda _: axes_delta() > 50, "Hiding X labels did not change the plot")
    click(275, 222)
    wait.until(lambda _: axes_delta() == 0, "X labels did not return")

    actions = ActionChains(browser)
    actions.w3c_actions.pointer_action.move_to_location(450, 385)
    actions.click_and_hold().pause(0.1).move_by_offset(78, -42).release()
    # Leave the plot before comparing so a hover tooltip cannot pass the test.
    actions.w3c_actions.pointer_action.move_to_location(930, 80)
    actions.perform()
    wait.until(lambda _: axes_delta() > 1000, "Dragging did not rotate the axes example")
    click(427, 168)
    wait.until(lambda _: axes_delta() == 0, "Reset did not restore the initial view")
    click(232, 168)
    wait.until(lambda _: axes_delta() > 1000, "Perspective did not change the axes example")

    browser.get(url + "?engineering")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    wait.until(lambda _: surface(200, 465, 600, 260)[0] > 6, "Missing technical drawing")
    click(123, 102)
    wait.until(lambda _: surface(260, 475, 500, 280)[0] > 20, "Missing model geometry")
    click(190, 102)
    wait.until(lambda driver: preview_color(driver, [102, 149, 202]), "Missing layer stack")
    click(260, 102)
    wait.until(lambda _: surface(170, 465, 420, 230)[0] > 128, "Missing scientific image")
    click(354, 102)
    wait.until(lambda _: surface(75, 460, 420, 230)[0] > 60, "Missing linked 3D plot")
    click(435, 102)
    wait.until(lambda driver: preview_color(driver, [255, 39, 119]), "Missing linked selection")
    colors, error = surface(20, 565, 290, 140)
    assert colors > 60 and not error, f"Missing scan or WebGL error: {colors}, {error}"

    def linked_rows():
        # Locate the selected table row and the pink outlines in the three views above it.
        rows, error = browser.execute_async_script("""
            const done = arguments[0];
            requestAnimationFrame(() => requestAnimationFrame(() => {
                const gl = document.querySelector("canvas").getContext("webgl2");
                const height = gl.drawingBufferHeight;
                const pixels = new Uint8Array(1000 * height * 4);
                gl.readPixels(0, 0, 1000, height, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
                const sums = [0, 0, 0, 0], counts = [0, 0, 0, 0];
                for (let y = 130; y < height; ++y) {
                    for (let x = 30; x < 1000; ++x) {
                        const i = ((height - 1 - y) * 1000 + x) * 4;
                        const [r, g, b] = [pixels[i], pixels[i+1], pixels[i+2]];
                        let col;
                        if (x === 500 && r === 0 && g === 0 && b === 128) col = 3;
                        else if (r >= 251 && Math.abs(g - 39) <= 4 && Math.abs(b - 119) <= 4)
                            col = x < 350 ? 0 : x < 675 ? 1 : 2;
                        else continue;
                        counts[col]++;
                        sums[col] += y;
                    }
                }
                done([sums.map((s, i) => s / (counts[i] || 1)), gl.getError()]);
            }));
        """)
        assert not error, f"WebGL error reading linked views: {error}"
        return rows

    before = linked_rows()
    assert min(before) > 130, f"Missing linked highlights: {before}"
    click(445, round(before[3]) - 44)
    wait.until(lambda _: all(130 < y < old - 10 for y, old in zip(linked_rows(), before)),
               "Selecting the first table row did not move the model, drawing and stack highlights")

    browser.get(url + "?styles&theme=3")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    # Modern Dark shows a blue accent swatch on the left and matching progress on the right.
    wait.until(lambda driver: preview_color(driver, [98, 168, 255]), "Missing style inspector or live preview")

    browser.get(url + "?nodes&dark")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    # The purple mixer title straddles the center of the initial studio view.
    wait.until(lambda driver: preview_color(driver, [83, 64, 126]), "Missing studio patch")
    click(160, 105)
    wait.until(lambda driver: preview_color(driver, [40, 88, 106]), "Missing file delivery graph")
    click(55, 105)
    wait.until(lambda driver: preview_color(driver, [83, 64, 126]), "Studio tab did not reopen")


def check_popouts(browser, url):
    browser.get(url)
    wait = WebDriverWait(browser, 30)
    wait.until(lambda d: not d.find_element(By.ID, "panel").is_displayed())
    home = browser.current_window_handle
    display_x = browser.execute_script("return innerWidth - 98")
    browser.execute_script("""
        const open = window.open;
        window.open = (...args) => {
            window.popupGesture = navigator.userActivation.isActive;
            return window.blockPopup ? null : open.apply(window, args);
        };
        window.blockPopup = true;
    """)

    def settle():
        browser.execute_async_script("""
            const done = arguments[0];
            requestAnimationFrame(() => requestAnimationFrame(() => done(true)));
        """)

    def click(x, y):
        actions = ActionChains(browser)
        actions.w3c_actions.pointer_action.move_to_location(x, y)
        actions.click().perform()

    def pop_out(x, y, title):
        before = set(browser.window_handles)
        click(x, y)
        wait.until(lambda d: len(d.window_handles) == len(before) + 1, title)
        child, = set(browser.window_handles) - before
        browser.switch_to.window(child)
        wait.until(lambda d: d.title == title and d.execute_script("""
            const canvas = document.querySelector("canvas");
            const top = canvas.getContext("2d").getImageData(0, 0, 200, 16);
            return new Set(new Uint32Array(top.data.buffer)).size > 10;
        """), f"Missing popup pixels for {title}")
        assert browser.execute_script("return !window.opener && !window.Module")
        return child

    def copy_notes():
        click(120, 128)
        ActionChains(browser).key_down(Keys.CONTROL).send_keys("a").key_up(Keys.CONTROL).perform()
        settle()
        return browser.execute_script("""
            const clipboardData = new DataTransfer();
            const event = new ClipboardEvent("copy", {clipboardData, cancelable: true, bubbles: true});
            document.querySelector("canvas").dispatchEvent(event);
            return clipboardData.getData("text/plain");
        """)

    # Block the first request. Dismiss its warning and retry in the original window.
    click(display_x, 110)
    wait.until(lambda d: d.execute_script("return window.popupGesture"))
    assert browser.window_handles == [home]
    browser.execute_script("window.blockPopup = false")
    ActionChains(browser).send_keys(Keys.ESCAPE).perform()
    settle()
    display = pop_out(display_x, 110, "Display Properties")
    click(250, 39)
    settle()
    assert copy_notes().startswith("Desktop Explorer")
    ActionChains(browser).send_keys("popout42").perform()
    settle()
    assert copy_notes() == "popout42"

    # Emulate a density change and a child larger than its parent in both axes.
    browser.execute_cdp_cmd("Emulation.setDeviceMetricsOverride", {
        "width": 1200, "height": 800, "deviceScaleFactor": 1.5, "mobile": False,
    })
    wait.until(lambda d: d.execute_script("""
        const c = document.querySelector("canvas");
        if (c.width !== 1800 || c.height !== 1200) return false;
        const corner = c.getContext("2d").getImageData(1700, 1150, 100, 50);
        return new Set(new Uint32Array(corner.data.buffer)).size >= 3;
    """), "The lower right popup tile did not render at the new density")

    browser.switch_to.window(home)
    settle()
    pop_out(298, 93, "My Computer")
    assert len(browser.window_handles) == 3
    browser.close()
    browser.switch_to.window(display)
    settle()
    click(1190, 9)
    wait.until(lambda d: d.window_handles == [home])
    browser.switch_to.window(home)
    settle()

    pop_out(display_x, 110, "Display Properties")
    assert copy_notes() == "popout42", "Reattaching lost the tab or edited text"
    ActionChains(browser).key_down(Keys.CONTROL).key_down(Keys.SHIFT).send_keys(Keys.F8).key_up(Keys.SHIFT).key_up(Keys.CONTROL).perform()
    wait.until(lambda d: d.window_handles == [home])
    browser.switch_to.window(home)
    settle()
    assert browser.execute_script('return !document.querySelector("canvas").getContext("webgl2").getError()')

    # Closing the second popup restored its MDI title button. Parent navigation
    # and graphics loss must each retire the remaining presentation resources.
    pop_out(298, 93, "My Computer")
    browser.switch_to.window(home)
    browser.refresh()
    wait.until(lambda d: d.window_handles == [home] and not d.find_element(By.ID, "panel").is_displayed())
    pop_out(display_x, 110, "Display Properties")
    browser.switch_to.window(home)
    browser.execute_script("""
        document.querySelector("canvas").getContext("webgl2").getExtension("WEBGL_lose_context").loseContext();
    """)
    wait.until(lambda d: d.window_handles == [home] and "lost" in d.find_element(By.ID, "panel").text)


def preview_color(browser, color):
    left, right, error = browser.execute_async_script("""
        const [r, g, b] = arguments[0], done = arguments[1];
        requestAnimationFrame(() => requestAnimationFrame(() => {
            const gl = document.querySelector("canvas").getContext("webgl2");
            const w = gl.drawingBufferWidth, h = gl.drawingBufferHeight;
            const data = new Uint8Array(w * h * 4);
            gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, data);
            const counts = [0, 0];
            for (let i = 0; i < data.length; i += 4) {
                if (Math.abs(data[i] - r) <= 4 && Math.abs(data[i + 1] - g) <= 4 &&
                    Math.abs(data[i + 2] - b) <= 4) {
                    counts[Number((i / 4) % w >= w / 2)]++;
                }
            }
            done([...counts, gl.getError()]);
        }));
    """, color)
    assert not error, f"WebGL error reading image previews: {error}"
    return min(left, right) > 100


def main(directory):
    options = webdriver.ChromeOptions()
    for arg in ("--headless", "--use-angle=swiftshader", "--enable-unsafe-swiftshader",
                "--window-size=1100,820"):
        options.add_argument(arg)
    if os.environ.get("CHROME_BIN"):
        options.binary_location = os.environ["CHROME_BIN"]
    driver = os.environ.get("CHROMEDRIVER") or shutil.which("chromedriver")
    if not driver:
        sys.exit("Set CHROMEDRIVER or install chromedriver on PATH.")

    # Serve below a project subpath, as GitHub Pages does.
    directory = Path(directory).resolve(strict=True)
    handler = partial(SimpleHTTPRequestHandler, directory=directory.parent)
    with ThreadingHTTPServer(("127.0.0.1", 0), handler) as server:
        Thread(target=server.serve_forever, daemon=True).start()
        try:
            with webdriver.Chrome(options=options, service=Service(driver)) as browser:
                url = f"http://127.0.0.1:{server.server_port}/{directory.name}/"
                check_demo(browser, url)
                check_popouts(browser, url)
        finally:
            server.shutdown()
    print("WebGL rendering, resize, pointer, keyboard, restart, PNG/JPEG previews, bitmap and TrueType fonts, theme switching, style editor, Framework Lab, axis labels, camera controls, plot exports, engineering tabs, node editor tabs and popup windows passed.")


if __name__ == "__main__":
    main(sys.argv[1])

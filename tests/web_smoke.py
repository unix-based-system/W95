"""Exercise the published demo with Chrome, ChromeDriver, and Selenium."""

import base64
import os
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

    # Open File with the pointer and activate its Exit mnemonic with the keyboard.
    actions = ActionChains(browser)
    actions.w3c_actions.pointer_action.move_to_location(16, 10)
    actions.click().perform()
    browser.execute_async_script("""
        const done = arguments[0];
        requestAnimationFrame(() => requestAnimationFrame(() => done(true)));
    """)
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
    picker = browser.find_element(By.ID, "image-file")
    # Intercept the system chooser, then let WebDriver make the selection.
    browser.execute_script("""
        const input = arguments[0];
        input.addEventListener("click", event => {
            event.preventDefault();
            input.dataset.opened = String(navigator.userActivation.isActive);
        }, {once: true});
    """, picker)
    actions = ActionChains(browser)
    actions.w3c_actions.pointer_action.move_to_location(372, 39)
    actions.click().perform()
    wait.until(lambda _: picker.get_attribute("data-opened") == "true",
               "The Open image toolbar action did not request a file during user activation")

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
    browser.get(url + "?scene")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    wait.until(lambda driver: preview_color(driver, [192, 192, 192]))

    def click(x, y):
        actions = ActionChains(browser)
        actions.w3c_actions.pointer_action.move_to_location(x, y)
        actions.click().perform()

    def surface():
        # Include only the center of the data area, excluding controls and metrics.
        return browser.execute_async_script("""
            const done = arguments[0];
            requestAnimationFrame(() => requestAnimationFrame(() => {
                const gl = document.querySelector("canvas").getContext("webgl2");
                const pixels = new Uint8Array(190 * 140 * 4);
                gl.readPixels(350, gl.drawingBufferHeight - 445, 190, 140,
                              gl.RGBA, gl.UNSIGNED_BYTE, pixels);
                const colors = new Set(new Uint32Array(pixels.buffer));
                done([colors.size, gl.getError()]);
            }));
        """)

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

    browser.get(url + "?nodes&dark")
    wait.until(lambda driver: not driver.find_element(By.ID, "panel").is_displayed())
    # The purple mixer title straddles the center of the initial studio view.
    wait.until(lambda driver: preview_color(driver, [83, 64, 126]), "Missing studio patch")
    click(160, 105)
    wait.until(lambda driver: preview_color(driver, [40, 88, 106]), "Missing file delivery graph")
    click(55, 105)
    wait.until(lambda driver: preview_color(driver, [83, 64, 126]), "Studio tab did not reopen")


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
                check_demo(browser, f"http://127.0.0.1:{server.server_port}/{directory.name}/")
        finally:
            server.shutdown()
    print("WebGL rendering, resize, pointer, keyboard, restart, PNG/JPEG previews, theme switching, axis labels, camera controls, plot exports and node editor tabs passed.")


if __name__ == "__main__":
    main(sys.argv[1])

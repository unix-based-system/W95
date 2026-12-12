"""Exercise the published demo with Chrome, ChromeDriver, and Selenium."""

import os
import shutil
import sys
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
    left, right, error = browser.execute_async_script("""
        const done = arguments[0];
        requestAnimationFrame(() => requestAnimationFrame(() => {
            const gl = document.querySelector("canvas").getContext("webgl2");
            const w = gl.drawingBufferWidth, h = gl.drawingBufferHeight;
            const data = new Uint8Array(w * h * 4);
            gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, data);
            const counts = [0, 0];
            for (let i = 0; i < data.length; i += 4) {
                if (data[i] === 255 && data[i + 1] === 236 && data[i + 2] === 155) {
                    counts[Number((i / 4) % w >= w / 2)]++;
                }
            }
            done([...counts, gl.getError()]);
        }));
    """)
    assert min(left, right) > 100 and not error, (left, right, error)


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
    print("WebGL rendering, resize, pointer, keyboard, restart, and PNG preview passed.")


if __name__ == "__main__":
    main(sys.argv[1])

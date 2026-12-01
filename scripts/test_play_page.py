#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

Checks that the game shows up in the browser,
that the persons walk around and that the player
can clear all persons.
"""
import io
import sys
import time

from PIL import Image, ImageChops, ImageStat
from playwright.sync_api import sync_playwright

START_TIMEOUT_SECS = 60
# A part of the simulation area, see src/main_window.cpp
SIM_AREA = (20, 60, 540, 640)
# Somewhere on the 'Clear all' button, at the top-left
CLEAR_ALL_BUTTON = {"x": 30, "y": 25}


def is_person_pixel(pixel):
    """Is this pixel part of a person, which is a red,
    green or blue globe? See create_globe in src/sim_widget.cpp"""
    bright = [c for c in pixel if c > 60]
    dark = [c for c in pixel if c <= 2]
    return len(bright) == 1 and len(dark) == 2


def count_person_pixels(shot):
    """Count the pixels in the simulation area that belong to persons."""
    area = shot.crop(SIM_AREA)
    return sum(1 for pixel in area.getdata() if is_person_pixel(pixel))


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1300})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = frame.screenshot()
            return Image.open(io.BytesIO(data)).convert("RGB")

        print("Waiting for the game to show up")
        deadline = time.time() + START_TIMEOUT_SECS
        shot = screenshot()
        while time.time() < deadline and count_person_pixels(shot) == 0:
            time.sleep(1)
            shot = screenshot()
        shot.save("play_page_start.png")
        n_before = count_person_pixels(shot)
        print(f"Person pixels at the start: {n_before}")
        assert n_before > 0, "No persons shown in the game"
        assert not errors, errors

        print("Checking that the persons walk around")
        time.sleep(2)
        later = screenshot()
        moved = ImageStat.Stat(ImageChops.difference(
            shot.crop(SIM_AREA), later.crop(SIM_AREA))).mean
        assert sum(moved) > 0.0, "The persons do not move"

        print("Clicking 'Clear all'")
        page.frame_locator("iframe").locator("body").click(
            position=CLEAR_ALL_BUTTON)
        time.sleep(1)
        end = screenshot()
        end.save("play_page_end.png")
        n_after = count_person_pixels(end)
        print(f"Person pixels after clearing: {n_after}")
        assert n_after == 0, "The persons were not cleared"
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()

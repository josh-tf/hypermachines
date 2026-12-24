"""The Hyper Blueprint Designers' build menu icons (assets/icons, committed): the game's Mk.3 icon with the size on a plate.
    ../tools/asset-export/export.sh vanilla Buildable/Factory/BlueprintDesigner
    ../.toolchains/py/bin/python scripts/make-designer-icons.py"""
from pathlib import Path

from machines import DESIGNERS
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1]
game = Image.open(next((root / "vanilla").rglob("IconDesc_BlueprintDesignerMK3_512.png"))).convert("RGBA").resize((512, 512), Image.LANCZOS)
for name, tiles in DESIGNERS.items():
    big = game.resize((1024, 1024), Image.LANCZOS)
    d = ImageDraw.Draw(big)
    d.rounded_rectangle((400, 740, 1000, 1000), 50, fill=(28, 30, 34, 255), outline=(250, 149, 73, 255), width=14)
    d.text((700, 870), "%d×%d" % (tiles, tiles), font=ImageFont.truetype("DejaVuSans-Bold.ttf", 165 if tiles < 10 else 135), fill="white", anchor="mm")
    for pixels in (256, 512):
        big.resize((pixels, pixels), Image.LANCZOS).save(root / ("assets/icons/T_%s_%d.png" % (name, pixels)))

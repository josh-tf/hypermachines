"""Renders the vanilla Mk.3 Blueprint Designer and ours, all at one scale, from the game's own parts laid out by machines.py's
designer_frame, as make-assets.py builds them. Headless Blender 4.3:

    ../tools/asset-export/export.sh vanilla Buildable/Factory/BlueprintDesigner
    blender -b --factory-startup --python scripts/render-designers.py -- <out dir>

Writes <out>/render-<name>.png, transparent, for make-banner.mjs (trim them into docs/media).
"""
import math
import sys
from pathlib import Path

import bpy

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT.parent / "tools/blender-parts"))
sys.path.insert(0, str(ROOT / "scripts"))
from machines import DESIGNERS, VANILLA_DESIGNER, designer_frame  # noqa: E402
from parts import render_look  # noqa: E402

FOLDER = ROOT / "vanilla/Exports/FactoryGame/Content/FactoryGame/Buildable/Factory/BlueprintDesigner"
TEXTURES = {"Foundations": "TX_BlueprintDesignerFoundations_BC", "Cage": "TX_BlueprintDesignerCage_BC",
            "Computer": "TX_BlueprintDesigner_Computer_BC", "Display": "TX_BlueprintDesignerMontiors"}
out = Path(sys.argv[sys.argv.index("--") + 1])
out.mkdir(parents=True, exist_ok=True)


def look(slot):
    kind = next(k for k in TEXTURES if k in slot.material.name)
    material = bpy.data.materials.get(kind + "_look")
    if not material:
        material = bpy.data.materials.new(kind + "_look")
        material.use_nodes = True
        nodes, shader = material.node_tree.nodes, material.node_tree.nodes["Principled BSDF"]
        image = nodes.new("ShaderNodeTexImage")
        image.image = bpy.data.images.load(str(FOLDER / "Textures" / (TEXTURES[kind] + ".png")))
        material.node_tree.links.new(image.outputs[0], shader.inputs["Base Color"])
        shader.inputs["Roughness"].default_value, shader.inputs["Specular IOR Level"].default_value = .9, .05  # or the floor glares
        if kind == "Display":
            material.node_tree.links.new(image.outputs[0], shader.inputs["Emission Color"])
            shader.inputs["Emission Strength"].default_value = 2
    slot.material = material


for name, tiles in {"BlueprintDesignerMk3": VANILLA_DESIGNER, **DESIGNERS}.items():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    meshes = {}

    def place(file, at, yaw=0, lying=False):  # Unreal cm to Blender: y and yaw the other way
        if file not in meshes:
            before = set(bpy.data.objects)
            bpy.ops.import_scene.gltf(filepath=str(FOLDER / "Mesh" / (file + ".glb")))
            meshes[file] = next(o for o in set(bpy.data.objects) - before if o.type == "MESH")
            for slot in meshes[file].material_slots:
                look(slot)
            meshes[file].location = (0, 0, -1e6)
            meshes[file].hide_render = True
        part = bpy.data.objects.new(file, meshes[file].data)
        bpy.context.collection.objects.link(part)
        part.location = (at[0], -at[1], at[2])
        part.scale = (100,) * 3
        part.rotation_mode = "XYZ"
        part.rotation_euler = (0, math.pi / 2 if lying else 0, -math.radians(yaw))
        return part

    parts = [place("SM_BlueprintDesigner_%s_01" % mesh, at, yaw, pitch == 90) for mesh, at, (pitch, yaw, _) in designer_frame(tiles)]
    parts.append(place("SM_BluerpintDesigner_Computer", (-3, -tiles * 400 - 346.5, 100)))
    bpy.context.view_layer.update()
    # The same camera angle for all, close enough that each fills its frame; make-banner.mjs sets them to one scale by width.
    render_look(str(out / name), [(-.62, 1, .62)], 1600, parts, 1.75, lens=60, clear=True)
    (out / (name + "_0.png")).rename(out / ("render-%s.png" % name))

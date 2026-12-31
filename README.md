# Hypermachines

![Hypermachines](docs/media/banner.png)

[![Get it on ficsit.app](https://img.shields.io/badge/Get%20it%20on-ficsit.app-f28a1e?style=for-the-badge)](https://ficsit.app/mod/Hypermachines)

An unofficial [Satisfactory](https://www.satisfactorygame.com/) mod, a companion to [Hyperbelt](https://github.com/josh-tf/hyperbelt) and [Hyperpipes](https://github.com/josh-tf/hyperpipes): additional tiers for every production machine, extractor and generator in the game, from the Constructor to the Nuclear Power Plant, plus the AWESOME Sink and Power Storage. Each comes in six tiers plus the Flux, whose rate you type into each machine, up to 240,000 items a minute.

Built for Satisfactory 1.2.6 (CL520140) with SML 3.12.1. Windows client, plus Windows and Linux dedicated servers. In beta.

**You'll need faster belts and pipes.** A vanilla belt (1,200 a minute) or pipe (600 m³) can't feed even a Mk.1, so use a mod whose belts and pipes keep up, such as [Hyperbelt](https://github.com/josh-tf/hyperbelt) and [Hyperpipes](https://github.com/josh-tf/hyperpipes).

**Why one machine is enough.** The game finishes at most one production cycle per machine per factory step, so a vanilla machine can't simply be sped up past a few thousand cycles a minute. A Hypermachine runs every cycle due in a step in one go. Its busiest input or output moves exactly its tier's belt or pipe rate, so **one belt or pipe of the same tier feeds it**, whatever the recipe. Every rate was checked on a dedicated server.

## What you get

![Hyperconstructor Mk.1 to Mk.6 and the Flux, with their rates: 2,400, 10,000, 30,000, 60,000, 90,000 and 120,000 a minute, and up to 240,000 on the Flux](docs/media/lineup-tiers.png)

**Production.** The Hypersmelter, Hyperconstructor, Hyperassembler, Hyperfoundry and Hypermanufacturer run every recipe the vanilla building has, alternates included.

![Hypersmelter, Hyperconstructor, Hyperassembler, Hyperfoundry and Hypermanufacturer](docs/media/lineup-production.png)

**Fluids.** The Hyperrefinery, Hyperpackager, Hyperblender, Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder do the same, with pipe ports at Hyperpipes' rates.

![Hyperrefinery, Hyperpackager, Hyperblender, Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder](docs/media/lineup-fluids.png)

**Extractors.** The Hyperminer, Hyper Water Extractor, Hyper Oil Extractor and Hyper Resource Well Pressurizer run at their tier's rate on water or a normal node, half on impure and double on pure (a pump at most 60,000 m³). The **Hyper Water Collector** and **Hyper Nitrogen Collector** take their fluid out of the air, so they work anywhere, and can package it too.

![Hyperminer, Hyper Resource Well Pressurizer, Hyper Oil Extractor, Hyper Water Extractor, Hyper Water Collector and Hyper Nitrogen Collector](docs/media/lineup-extractors.png)

**Power.** The Hyper Coal Generator, Hyper Fuel Generator, Hyper Nuclear Power Plant and Hyper Geothermal Generator make 10 to 250 times a vanilla generator's power. Those that burn fuel use as many times the fuel and water. The **Hyper Power Storage** holds 1,000 to 25,000 MWh. From Mk.2 it is a cluster of batteries: build it on foundations.

![Hyper Coal Generator, Hyper Fuel Generator, Hyper Nuclear Power Plant and Hyper Geothermal Generator](docs/media/lineup-power.png)

**AWESOME Sink.** The Hyper AWESOME Sink takes up to its tier's belt rate from its one belt, for the same points an item as the vanilla sink.

**Blueprint Designers.** Four sizes bigger than the vanilla Mk.3, which is 6 foundations a side: Large (8), Huge (12), Giant (16) and Flux (24). Blueprints saved in them don't load into the smaller vanilla designers.

![The vanilla Mk.3 Blueprint Designer beside the Hyper Blueprint Designer Large, Huge, Giant and Flux, to scale: 6, 8, 12, 16 and 24 foundations a side](docs/media/lineup-designers.png)

**The Flux** has no fixed rate. Use a placed one (the interact key) and type its rate; **Machine menu** in that window opens the machine's own, to pick a recipe. The save and blueprints keep the rate, and copy and paste carries it to another (except on the AWESOME Sink and Power Storage).

**Somersloops** work in Mk.1 to Mk.4 of the production machines that take them in vanilla. **Power shards** don't work in any Hypermachine: for a faster one, build the next tier.

**[Machines](https://github.com/josh-tf/hypermachines/wiki/Machines)** on the wiki has the details of each machine and the Flux.

## Get started

1. Research the **Hypermachines** tree in the MAM, one tier at a time. Each research unlocks that tier of every machine (the Hyper Nitrogen Collector starts with Mk.2's). The Blueprint Designers have their own line of research there.
2. Build them from the build menu: most have their own section, after the game's (**Manufacturers (Hyperconstructor)**, for example). Prefer them in one place? Pause menu > **Mods** > **Hypermachines** > **Show in the Hyper build menu tab** moves them to their own **Hyper** tab, shared with the other Hyper mods when installed.
3. Feed them with belts and pipes of the same tier, and take byproducts away, as in vanilla.

**Upgrading.** Aim a Hypermachine at another tier of the same machine, or at the vanilla building it's based on, and build it right there. It keeps its belts, pipes, power, recipe, contents and standby, and you get the old one's parts back, with anything that doesn't fit.

| Tier | Busiest belt | Busiest pipe | Generators | Research (MAM) | Build cost |
| --- | --- | --- | --- | --- | --- |
| Mk.1 | 2,400/min | 1,200 m³/min | 10× vanilla | 50 Heavy Modular Frame, 100 Computer, 200 Alclad Aluminum Sheet, 200 Aluminum Casing | 10 Heavy Modular Frame, 20 Computer, 50 Alclad Aluminum Sheet, 50 Aluminum Casing |
| Mk.2 | 10,000/min | 2,400 m³/min | 25× | 50 Fused Modular Frame, 50 Supercomputer, 50 Turbo Motor, 500 Steel Pipe | 10 Fused Modular Frame, 5 Supercomputer, 5 Turbo Motor, 100 Steel Pipe |
| Mk.3 | 30,000/min | 6,000 m³/min | 50× | 200 Ficsite Trigon, 100 Time Crystal, 50 Superposition Oscillator | 20 Fused Modular Frame, 50 Ficsite Trigon, 25 Time Crystal, 5 Superposition Oscillator |
| Mk.4 | 60,000/min | 15,000 m³/min | 100× | 50 Fused Modular Frame, 100 Cooling System, 50 Radio Control Unit, 250 SAM Fluctuator | 20 Fused Modular Frame, 10 Cooling System, 10 Radio Control Unit, 50 SAM Fluctuator |
| Mk.5 | 90,000/min | 30,000 m³/min | 175× | 200 Dark Matter Crystal, 50 Pressure Conversion Cube, 50 Neural-Quantum Processor | 25 Fused Modular Frame, 50 Dark Matter Crystal, 10 Pressure Conversion Cube, 5 Neural-Quantum Processor |
| Mk.6 | 120,000/min | 60,000 m³/min | 250× | 100 Singularity Cell, 100 Neural-Quantum Processor, 100 Superposition Oscillator, 250 Fused Modular Frame | 50 Fused Modular Frame, 100 Dark Matter Crystal, 10 Singularity Cell, 10 Neural-Quantum Processor, 10 Superposition Oscillator |
| Flux | up to 240,000, as you type | up to 60,000 m³ | up to 250× | 200 Singularity Cell, 200 Neural-Quantum Processor, 500 Dark Matter Crystal, 200 Superposition Oscillator | 50 Fused Modular Frame, 200 Dark Matter Crystal, 20 Singularity Cell, 20 Neural-Quantum Processor, 20 Superposition Oscillator |

Every machine of a tier costs the same.

**Settings.** Each save has two, under pause menu > **Mod Savegame Settings**. Both apply straight away, to every player:

- **Research and build costs:** **Standard** (the costs above, with any changes other mods make to them), **Early game** (parts you can make much sooner) or **Free** (no parts, but research is still done in order). Dismantling gives back what a building costs at the time, not what you paid.
- **Power use (%):** how much power the machines draw, from 0 to 200% of their normal figures. It is 100% unless you change it.

**[Tiers and numbers](https://github.com/josh-tf/hypermachines/wiki/Tiers-and-Numbers)** on the wiki has the Early game and Blueprint Designer costs, and what each machine draws, makes and burns.

**[Wiki](https://github.com/josh-tf/hypermachines/wiki)** · [Report a problem](https://github.com/josh-tf/hypermachines/issues)

Use the same mod version on host and clients, and keep a backup of saves you test with.

## Works with

None of these are needed, but they work well together:

- **[Hyperbelt](https://github.com/josh-tf/hyperbelt)**: one belt of the same tier feeds a machine, whatever the recipe.
- **[Hyperpipes](https://github.com/josh-tf/hyperpipes)**: the same for fluids.
- **[Hypermonitors](https://github.com/josh-tf/hypermonitors)**: monitors show what a machine makes, how close it is to full speed and the power it uses. Generators, sinks and power storage work too.

## Help translate

Hypermachines follows your game's language. It comes in English, German, French, Italian, Spanish, Brazilian Portuguese, Polish, Russian, Ukrainian, Japanese, Korean, and Simplified and Traditional Chinese.

The translations are AI-made, so some lines may sound wrong. Fixes and new languages are welcome:

- **On GitHub:** edit your language's file in [translations](https://github.com/josh-tf/hypermachines/tree/main/translations) and open a pull request. For a new language, copy `en.po` and fill in each `msgstr`.
- **By email:** send the English line and your better version to `satisfactory (at) josh.tf`.

## See also

Hypermachines is part of **[the Hyper series](https://github.com/josh-tf/hyper-series)**. That page shows all the mods and how they work together.

- **[Hyperbelt](https://ficsit.app/mod/Hyperbelt)** ([GitHub](https://github.com/josh-tf/hyperbelt)): six tiers of belt and lift plus the Flux, up to 240,000 items a minute.
- **[Hyperpipes](https://ficsit.app/mod/Hyperpipes)** ([GitHub](https://github.com/josh-tf/hyperpipes)): six tiers of pipe up to 60,000 m³ a minute, plus the Flux, with junctions, a pump, valves and fluid buffers that keep up.
- **[Hyperdrones](https://github.com/josh-tf/hyperdrones)**: drone ports and drones in six tiers plus the Flux, with routes of many stops.
- **[Hypermonitors](https://github.com/josh-tf/hypermonitors)**: monitors for belts, pipes, machines, power and drone ports, and screens that list them all.
- **[Teleport Logistics](https://ficsit.app/mod/TeleportLogistics)** ([GitHub](https://github.com/josh-tf/teleport-logistics)): send items and fluids between distant factories, and travel between your outposts.
- **[Hypertweaks](https://ficsit.app/mod/Hypertweaks)** ([GitHub](https://github.com/josh-tf/hypertweaks)): 27 quality of life settings, all off until you change one.
- **[Hyperdepot](https://ficsit.app/mod/Hyperdepot)** ([GitHub](https://github.com/josh-tf/hyperdepot)): put items from the Dimensional Depot onto belts, and upload or restock with a key.
- **[Hyperspawner](https://ficsit.app/mod/Hyperspawner)** ([GitHub](https://github.com/josh-tf/hyperspawner)): item and fluid spawners and sinks, for testing.

## Development

```sh
bash scripts/build.sh
```

`scripts/self-test.sh` builds a copy that checks every machine's rates on a dedicated server, before and after a save and load. The banner, logo and renders in `docs/media` come from `scripts/render-looks.py --clear` (renders) and `node scripts/make-banner.mjs` (layout); the pause menu icon from `scripts/make-icon.py`.

[Roadmap and status](docs/roadmap.md) · [Research and measurements](research/findings.md)

`translations/` holds the text of the mod, one `.po` file per language. English comes from the source, so change it there and run `python3 scripts/localize.py`. To add a language, copy `en.po` to its code (`de.po`, `pt-BR.po`) and translate each `msgstr`. The build compiles them into the mod.

## Credits

Machine models are the game's own, with per-tier lights and parts added. Satisfactory and FICSIT belong to Coffee Stain.

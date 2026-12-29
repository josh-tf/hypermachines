# Hypermachines

![Hypermachines](docs/media/banner.png)

[![Get it on ficsit.app](https://img.shields.io/badge/Get%20it%20on-ficsit.app-f28a1e?style=for-the-badge)](https://ficsit.app/mod/Hypermachines)

An unofficial [Satisfactory](https://www.satisfactorygame.com/) mod, a companion to [Hyperbelt](https://github.com/josh-tf/hyperbelt) and [Hyperpipes](https://github.com/josh-tf/hyperpipes): additional tiers for every production machine, extractor and generator in the game, from the Constructor to the Nuclear Power Plant, plus the AWESOME Sink and Power Storage. Each comes in six tiers plus the Flux, whose rate you type into each machine, up to 240,000 items a minute.

Built for Satisfactory 1.2.6 (CL520140) with SML 3.12.1. Windows client, plus Windows and Linux dedicated servers. In beta.

**You'll need faster belts and pipes.** A vanilla belt (1,200 a minute) or pipe (600 m³) can't feed even a Mk.1, so use a mod whose belts and pipes keep up, such as [Hyperbelt](https://github.com/josh-tf/hyperbelt) and [Hyperpipes](https://github.com/josh-tf/hyperpipes).

**Why one machine is enough.** The game finishes at most one production cycle per machine per factory step, so a vanilla machine can't simply be sped up past a few thousand cycles a minute. A Hypermachine runs every cycle due in a step in one go, with slots far larger than a stack, and pulls from its belts and pipes as fast as they deliver. Each tier is sized so that **one belt or pipe of the same tier feeds it**, whatever the recipe: its busiest input or output moves exactly the tier's belt rate, or Hyperpipes' rate on a pipe. Every rate was checked on a dedicated server.

## What you get

### Six tiers and the Flux

![Hyperconstructor Mk.1 to Mk.6 and the Flux, with their rates: 2,400, 10,000, 30,000, 60,000, 90,000 and 120,000 a minute, and up to 240,000 on the Flux](docs/media/lineup-tiers.png)

Each tier matches a Hyperbelt tier: its busiest belt moves 2,400 to 120,000 items a minute, and its busiest pipe 1,200 to 60,000 m³, Hyperpipes' rates. The Flux runs at the rate you type, up to 240,000. Every tier has its own coloured lights.

### Production

![Hypersmelter, Hyperconstructor, Hyperassembler, Hyperfoundry and Hypermanufacturer](docs/media/lineup-production.png)

The **Hypersmelter, Hyperconstructor, Hyperassembler, Hyperfoundry and Hypermanufacturer** run every recipe the vanilla building has, alternates included. Each one's busiest input or output moves its tier's belt rate, so one belt of the tier always keeps it fed, however many inputs the recipe has.

### Fluids

![Hyperrefinery, Hyperpackager, Hyperblender, Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder](docs/media/lineup-fluids.png)

The **Hyperrefinery, Hyperpackager, Hyperblender, Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder** do the same, with their pipe ports at Hyperpipes' rates. That includes the Converter's recipe with no ingredients. The Converter, Particle Accelerator and Quantum Encoder draw their recipe's average power steadily, rather than the vanilla rise and fall.

### Extractors

![Hyperminer, Hyper Resource Well Pressurizer, Hyper Oil Extractor, Hyper Water Extractor, Hyper Water Collector and Hyper Nitrogen Collector](docs/media/lineup-extractors.png)

- **Hyperminer:** mines its tier's belt rate on a normal node, half on impure and double on pure.
- **Hyper Water Extractor** and **Hyper Oil Extractor:** pump their tier's pipe rate (oil by node purity, as vanilla).
- **Hyper Resource Well Pressurizer:** makes every Resource Well Extractor on its well pump its tier's pipe rate.

A pump never goes over 60,000 m³ a minute, all one port can pass.

### Collectors

- **Hyper Water Collector:** takes water out of the air, so it works anywhere: on land, on a foundation or up a tower. It collects its tier's pipe rate, 1,200 to 60,000 m³ a minute, for the same power as a Hyper Water Extractor (80 MW at Mk.1, 833 MW at Mk.6).
- **Hyper Nitrogen Collector:** collects Nitrogen Gas in the same way. It unlocks with Hypermachines Mk.2 and draws 7.5 times the power (597 MW at Mk.1, 6,244 MW at Mk.6), because nitrogen otherwise only comes from resource wells.

Both are built on the Packager's frame and package as it does. Feed Empty Canisters (water, 1 m³ each) or Empty Fluid Tanks (nitrogen, 4 m³ each) to its belt input and it fills those first, at up to 1,200 Packaged Water or 300 Packaged Nitrogen Gas a minute at Mk.1. What it collects beyond that goes out its pipe. Connect a belt, a pipe or both.

### Power

![Hyper Coal Generator, Hyper Fuel Generator, Hyper Nuclear Power Plant and Hyper Geothermal Generator](docs/media/lineup-power.png)

The **Hyper Coal Generator, Hyper Fuel Generator and Hyper Nuclear Power Plant** make 10, 25, 50, 100, 175 and 250 times a vanilla generator's power from Mk.1 to Mk.6, burning that many times the fuel and water: a Mk.6 Nuclear Power Plant makes 625,000 MW from 50 uranium rods a minute. The **Hyper Geothermal Generator** makes the same multiple of a vanilla one's power on its geyser.

### AWESOME Sink

![Hyper AWESOME Sink Mk.1 to Mk.6 and the Flux: 2,400 to 120,000 items a minute, and up to 240,000 on the Flux](docs/media/lineup-sink.png)

The **Hyper AWESOME Sink** takes up to its tier's belt rate from its one belt, 2,400 to 120,000 items a minute (the Flux up to 240,000), for the same points an item as the vanilla sink. It draws power only while it sinks. It has no copy and paste.

### Power Storage

![Hyper Power Storage Mk.1 to Mk.6 and the Flux: one battery, then clusters of 3, 5 and 9, holding 1,000 to 25,000 MWh](docs/media/lineup-storage.png)

The **Hyper Power Storage** holds 10, 25, 50, 100, 175 and 250 times a vanilla battery from Mk.1 to Mk.6, 1,000 to 25,000 MWh, and charges at as many MW, so every tier fills in an hour. The Flux holds what you type, up to 25,000 MWh (typing less than it holds loses the rest). It gives out as fast as the grid needs and draws nothing. It has no copy and paste.

From Mk.2 it is a cluster of batteries, one on each foundation (3 in a row at Mk.2, 5 in a plus at Mk.3, 3 × 3 from Mk.4):

- **Build it on foundations.** Only the middle battery has legs, so on uneven ground the others float or sink.
- **One mast takes the power line:** the one with a glowing ring under its connector. At Mk.1 and Mk.2 it is the middle battery's, as vanilla. From Mk.3 the middle one is boxed in, so it is the mast of the next battery out on the side the masts face. The other masts look the same but take no wire.

### Blueprint Designers

![The vanilla Mk.3 Blueprint Designer beside the Hyper Blueprint Designer Large, Huge, Giant and Flux, to scale: 6, 8, 12, 16 and 24 foundations a side](docs/media/lineup-designers.png)

Four Blueprint Designers bigger than the vanilla Mk.3, which is 6 × 6 × 6 foundations:

| Designer | Foundations | Metres a side | Cost |
| --- | --- | --- | --- |
| **Hyper Blueprint Designer Large** | 8 × 8 × 8 | 64 | 2 × the Mk.3 |
| **Hyper Blueprint Designer Huge** | 12 × 12 × 12 | 96 | 3 × the Mk.3 |
| **Hyper Blueprint Designer Giant** | 16 × 16 × 16 | 128 | 4 × the Mk.3 |
| **Hyper Blueprint Designer Flux** | 24 × 24 × 24 | 192 | 6 × the Mk.3 |

They work as the vanilla ones do. A blueprint saved in one of these does not load into the smaller vanilla designers. Each has its own research in the Hypermachines tree, one after the other, with no machine tier needed first.

### Power draw

A machine's draw grows more slowly than its rate (rate to the power 0.6), so bigger machines cost less per item. A Hyperconstructor draws 55 MW at Mk.1 and 580 MW at Mk.6. A Hyperminer Flux at 240,000 a minute draws 2,839 MW, against 45,000 MW for the 1,000 Miner Mk.3s it replaces.

### Somersloops and power shards

Mk.1 to Mk.4 take **Somersloops**, in the machines whose vanilla building takes them (every production machine except the Packager). A full set doubles the output from the same ingredients, for four times the power, as in vanilla. The output can then need a faster belt or pipe than the machine's tier: a full Mk.4 makes up to 120,000 a minute, which takes a Mk.6 belt.

Mk.5, Mk.6 and the Flux take no Somersloops. **Power shards** don't work in any Hypermachine: for a faster one, build the next tier. The machine's window covers the shard slots and says so.

### The Flux

The Flux has no fixed rate. Use a placed one (the interact key) and type a rate: items a minute for its busiest belt, m³ for a pump, fuel a minute for a generator, MW for the Geothermal, or MWh for Power Storage. Enter sets it; E or Esc closes the window.

- **Copy and paste** carry the rate to another Flux of the same machine (not the AWESOME Sink or Power Storage, which have none).
- **A new Flux** starts at the last rate you gave that machine (each player has their own).
- **Blueprints** keep the rate of each Flux in them.
- **The save** keeps each one's rate.

## Get started

1. Research the **Hypermachines** tree in the MAM, one tier at a time. Each research unlocks that tier of every machine.
2. Build them from the build menu: each machine has its own section, after the game's (**Manufacturers (Hyperconstructor)**, for example). Prefer them in one place? Pause menu > **Mods** > **Hypermachines** > **Show in the Hyper build menu tab** moves them to their own **Hyper** tab, shared with the other Hyper mods when installed.
3. Feed them with belts and pipes that keep up, such as **[Hyperbelt](https://github.com/josh-tf/hyperbelt)** and **[Hyperpipes](https://github.com/josh-tf/hyperpipes)** of the same tier.

**Upgrading.** Aim a Hypermachine at another tier of the same machine, or at the vanilla building it's based on, and build it right there. It keeps its belts, pipes, power, recipe, contents and standby, and you get the old one's parts back. Somersloops stay where the new tier takes them, and a battery keeps its charge. What doesn't fit comes back to you with the parts.

| Tier | Busiest belt | Busiest pipe | Generators | Research (MAM) | Build cost |
| --- | --- | --- | --- | --- | --- |
| Mk.1 | 2,400/min | 1,200 m³/min | 10× vanilla | 50 Heavy Modular Frame, 100 Computer, 200 Alclad Aluminum Sheet, 200 Aluminum Casing | 10 Heavy Modular Frame, 20 Computer, 50 Alclad Aluminum Sheet, 50 Aluminum Casing |
| Mk.2 | 10,000/min | 2,400 m³/min | 25× | 50 Fused Modular Frame, 50 Supercomputer, 50 Turbo Motor, 500 Steel Pipe | 10 Fused Modular Frame, 5 Supercomputer, 5 Turbo Motor, 100 Steel Pipe |
| Mk.3 | 30,000/min | 6,000 m³/min | 50× | 200 Ficsite Trigon, 100 Time Crystal, 50 Superposition Oscillator | 20 Fused Modular Frame, 50 Ficsite Trigon, 25 Time Crystal, 5 Superposition Oscillator |
| Mk.4 | 60,000/min | 15,000 m³/min | 100× | 50 Fused Modular Frame, 100 Cooling System, 50 Radio Control Unit, 250 SAM Fluctuator | 20 Fused Modular Frame, 10 Cooling System, 10 Radio Control Unit, 50 SAM Fluctuator |
| Mk.5 | 90,000/min | 30,000 m³/min | 175× | 200 Dark Matter Crystal, 50 Pressure Conversion Cube, 50 Neural-Quantum Processor | 25 Fused Modular Frame, 50 Dark Matter Crystal, 10 Pressure Conversion Cube, 5 Neural-Quantum Processor |
| Mk.6 | 120,000/min | 60,000 m³/min | 250× | 100 Singularity Cell, 100 Neural-Quantum Processor, 100 Superposition Oscillator, 250 Fused Modular Frame | 50 Fused Modular Frame, 100 Dark Matter Crystal, 10 Singularity Cell, 10 Neural-Quantum Processor, 10 Superposition Oscillator |
| Flux | up to 240,000, as you type | up to 60,000 m³ | up to 250× | 200 Singularity Cell, 200 Neural-Quantum Processor, 500 Dark Matter Crystal, 200 Superposition Oscillator | 50 Fused Modular Frame, 200 Dark Matter Crystal, 20 Singularity Cell, 20 Neural-Quantum Processor, 20 Superposition Oscillator |

**Costs.** Each save has a **Research and build costs** setting, under pause menu > **Mod Savegame Settings**. It applies straight away, to every player:

- **Standard:** the costs above. Changes other mods make to them, such as ContentLib patches, are kept.
- **Early game:** parts you can make much sooner, in the table below.
- **Free:** no parts needed. Research is still done in order.

| Early game | Research (MAM) | Build cost |
| --- | --- | --- |
| Mk.1 | 50 Modular Frame, 50 Motor, 200 Steel Beam | 10 Modular Frame, 10 Motor, 50 Steel Beam |
| Mk.2 | 100 Modular Frame, 100 Motor, 100 Encased Industrial Beam | 15 Modular Frame, 15 Motor, 30 Encased Industrial Beam |
| Mk.3 | 25 Heavy Modular Frame, 100 Motor, 200 Encased Industrial Beam | 5 Heavy Modular Frame, 20 Motor, 50 Encased Industrial Beam |
| Mk.4 | 50 Heavy Modular Frame, 50 Computer, 200 Plastic | 10 Heavy Modular Frame, 10 Computer, 50 Plastic |
| Mk.5 | 50 Heavy Modular Frame, 100 Computer, 200 Alclad Aluminum Sheet | 15 Heavy Modular Frame, 20 Computer, 50 Alclad Aluminum Sheet |
| Mk.6 | 100 Heavy Modular Frame, 100 Computer, 300 Alclad Aluminum Sheet | 20 Heavy Modular Frame, 30 Computer, 100 Alclad Aluminum Sheet |
| Flux | 100 Heavy Modular Frame, 200 Computer, 300 Alclad Aluminum Sheet, 300 Aluminum Casing | 30 Heavy Modular Frame, 40 Computer, 100 Alclad Aluminum Sheet, 100 Aluminum Casing |

A Blueprint Designer costs 15 Modular Frame, 50 Steel Beam and 50 Cable on Early game, and its research 10 Modular Frame and 100 Cable, times 2, 3, 4 or 6 by size. Dismantling gives back what a building costs at the time, not what you paid.

**Power use.** In the same place, **Power use (%)** sets how much power the machines draw, from 0 to 200% of their normal figures. Generators and power storage stay the same. It is 100% unless you change it, and also applies straight away, to every player. At 0% they draw next to nothing, but still need a power line.

Every machine of a tier costs the same. Byproducts must still be taken away, as in vanilla.

[Report a problem](https://github.com/josh-tf/hypermachines/issues)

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

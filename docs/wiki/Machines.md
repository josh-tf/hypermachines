# Machines

Rates, costs and power for every tier are in [Tiers and numbers](Tiers-and-Numbers).

## Production machines

The Hypersmelter, Hyperconstructor, Hyperassembler, Hyperfoundry, Hypermanufacturer, Hyperrefinery, Hyperpackager, Hyperblender, Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder run every recipe the vanilla building has, alternates included.

- **Speed.** The recipe's busiest input or output moves the tier's belt rate, or the tier's pipe rate if a pipe reaches its limit first. Everything else runs in step, so it needs less.
- **Byproducts** must still be taken away, as in vanilla. A full output stops the machine.
- **Steady power.** The Hyperconverter, Hyper Particle Accelerator and Hyper Quantum Encoder draw their recipe's average power steadily, not the vanilla rise and fall.

## Extractors

![Hyperminer, Hyper Resource Well Pressurizer, Hyper Oil Extractor, Hyper Water Extractor, Hyper Water Collector and Hyper Nitrogen Collector](images/lineup-extractors.png)

- **Hyperminer:** mines its tier's belt rate on a normal node, half on an impure one and double on a pure one. On a pure node it needs a belt twice as fast as its tier's.
- **Hyper Water Extractor:** pumps its tier's pipe rate.
- **Hyper Oil Extractor:** pumps its tier's pipe rate on a normal node, half on impure and double on pure.
- **Hyper Resource Well Pressurizer:** makes every Resource Well Extractor on its well pump the tier's pipe rate, by node purity in the same way. The extractors stay the game's own.

A pump never goes over 60,000 m³ a minute, all one port can pass. A Flux extractor runs at the rate you type on any node, whatever its purity.

## Collectors

The **Hyper Water Collector** and **Hyper Nitrogen Collector** take their fluid out of the air, at their tier's pipe rate. They need no water or node, so you can build them on land, on a foundation or up a tower.

- The Hyper Water Collector draws the same power as a Hyper Water Extractor.
- The Hyper Nitrogen Collector draws 7.5 times as much, because nitrogen otherwise only comes from resource wells. Its Mk.1 and Mk.2 both unlock with the Hypermachines Mk.2 research.

They also package. Feed the belt input **Empty Canisters** (water, 1 m³ each) or **Empty Fluid Tanks** (nitrogen, 4 m³ each) and the collector fills those first: up to 1,200 Packaged Water or 300 Packaged Nitrogen Gas a minute at Mk.1. The rest goes out its pipe. Connect a belt, a pipe or both.

## Generators

![Hyper Coal Generator, Hyper Fuel Generator, Hyper Nuclear Power Plant and Hyper Geothermal Generator](images/lineup-power.png)

The Hyper Coal Generator, Hyper Fuel Generator and Hyper Nuclear Power Plant make 10, 25, 50, 100, 175 and 250 times a vanilla generator's power from Mk.1 to Mk.6, and burn that many times the fuel and water. The Hyper Geothermal Generator makes the same multiple of what a vanilla one makes on its geyser.

## Power Storage

![Hyper Power Storage Mk.1 to Mk.6 and the Flux: one battery, then clusters of 3, 5 and 9](images/lineup-storage.png)

The Hyper Power Storage holds 10 to 250 times a vanilla battery and charges at as many MW as it holds MWh, so an empty one fills in an hour at full charge. It gives out power as fast as the grid needs and draws none itself.

From Mk.2 it is a cluster, one battery on each foundation: 3 in a row at Mk.2, 5 in a plus at Mk.3 and 3 × 3 from Mk.4.

- **Build it on foundations.** Only the middle battery has legs, so on uneven ground the others float or sink.
- **One mast takes the power line:** the one with a glowing ring under its connector. At Mk.1 and Mk.2 it is the middle battery's. From Mk.3 it is the next battery out, on the side the masts face. The other masts look the same but take no wire.

## AWESOME Sink

![Hyper AWESOME Sink Mk.1 to Mk.6 and the Flux](images/lineup-sink.png)

The Hyper AWESOME Sink takes up to its tier's belt rate from its one belt, for the same points an item as the vanilla sink. It draws power only while it sinks.

## Blueprint Designers

![The vanilla Mk.3 Blueprint Designer beside the Hyper Blueprint Designer Large, Huge, Giant and Flux, to scale](images/lineup-designers.png)

| Designer | Foundations | Metres a side |
| --- | --- | --- |
| Vanilla Mk.3 | 6 × 6 × 6 | 48 |
| Hyper Blueprint Designer Large | 8 × 8 × 8 | 64 |
| Hyper Blueprint Designer Huge | 12 × 12 × 12 | 96 |
| Hyper Blueprint Designer Giant | 16 × 16 × 16 | 128 |
| Hyper Blueprint Designer Flux | 24 × 24 × 24 | 192 |

They work as the vanilla ones do. A blueprint saved in one does not load into the smaller vanilla designers. Each has its own research in the Hypermachines tree, one after the other, with no machine tier needed first.

## The Flux

A Flux has no fixed rate. Use a placed one (the interact key), type a rate and press Enter, or click **Set rate**. The buttons under the box fill in each tier's rate and the most it can do. **Cancel**, your interact key or Esc closes the window. Tab moves between its buttons and fields, and Enter or Space presses the button with the white outline. **Machine menu** opens the machine's own window, where you pick its recipe.

| Machine | What you type | Most |
| --- | --- | --- |
| Production machines | items a minute through the busiest belt, or m³ through the busiest pipe | 240,000 (60,000 m³ on a pipe) |
| Hyperminer, Hyper AWESOME Sink | items a minute | 240,000 |
| Pumps and collectors | m³ a minute | 60,000 |
| Hyper Resource Well Pressurizer | m³ a minute from each extractor | 60,000 |
| Hyper Coal Generator | Coal a minute | 3,750 |
| Hyper Fuel Generator | m³ of Fuel a minute | 5,000 |
| Hyper Nuclear Power Plant | Uranium Fuel Rods a minute | 50 |
| Hyper Geothermal Generator | MW on average on a normal geyser | 50,000 |
| Hyper Power Storage | MWh it holds | 25,000 |

- **A new Flux** starts at the last rate you gave that machine, or at its Mk.1's rate if you haven't yet. Each player has their own.
- **Copy and paste** carry the rate to another Flux of the same machine.
- **Blueprints and the save** keep each Flux's rate.
- **Power Storage:** typing less than it holds loses the rest.

The Hyper AWESOME Sink and Hyper Power Storage have no copy and paste, in any tier.

## Upgrading

Aim a Hypermachine at another tier of the same machine, up or down, or at the vanilla building it's based on, and build it right there.

- It keeps its belts, pipes, power, recipe, contents and standby. You get the old one's parts back, with anything that doesn't fit.
- Somersloops stay where the new tier takes them.
- A battery keeps its charge, up to what the new one holds.
- A Flux built over another tier starts at that tier's rate. Built over a vanilla extractor, it starts at what that one made.

A collector can't be built over a Packager, though it looks like one.

## Somersloops and power shards

**Somersloops** work in Mk.1 to Mk.4 of every production machine except the Hyperpackager, as the vanilla Packager takes none. A full set doubles the output from the same ingredients, for four times the power, as in vanilla. The output can then need a faster belt or pipe than the machine's tier: a full Mk.4 makes up to 120,000 a minute, which takes a Mk.6 belt. Mk.5, Mk.6 and the Flux take none.

**Power shards** don't work in any Hypermachine. Its window covers the shard slots and says so. For a faster machine, build the next tier.

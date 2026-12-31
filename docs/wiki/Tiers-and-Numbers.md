# Tiers and numbers

These are the figures for Hypermachines 0.8.1, on the **Standard** cost setting and 100% power use unless it says otherwise.

## Rates

| Tier | Busiest belt | Busiest pipe | Generators and Power Storage |
| --- | --- | --- | --- |
| Mk.1 | 2,400/min | 1,200 m³/min | 10 × vanilla |
| Mk.2 | 10,000/min | 2,400 m³/min | 25 × |
| Mk.3 | 30,000/min | 6,000 m³/min | 50 × |
| Mk.4 | 60,000/min | 15,000 m³/min | 100 × |
| Mk.5 | 90,000/min | 30,000 m³/min | 175 × |
| Mk.6 | 120,000/min | 60,000 m³/min | 250 × |
| Flux | up to 240,000/min | up to 60,000 m³/min | up to 250 × |

These match the default speeds of [Hyperbelt](https://github.com/josh-tf/hyperbelt) and [Hyperpipes](https://github.com/josh-tf/hyperpipes). If you change those mods' speeds, the machines don't follow.

## Generators

What each tier makes, and the fuel and water it uses a minute on Coal, Fuel or Uranium Fuel Rods.

| Tier | Hyper Coal Generator | Hyper Fuel Generator | Hyper Nuclear Power Plant | Hyper Geothermal Generator |
| --- | --- | --- | --- | --- |
| Mk.1 | 750 MW: 150 Coal, 450 m³ water | 2,500 MW: 200 m³ Fuel | 25,000 MW: 2 Uranium Fuel Rods, 2,400 m³ water | 2,000 MW |
| Mk.2 | 1,875 MW: 375 Coal, 1,125 m³ water | 6,250 MW: 500 m³ Fuel | 62,500 MW: 5 Uranium Fuel Rods, 6,000 m³ water | 5,000 MW |
| Mk.3 | 3,750 MW: 750 Coal, 2,250 m³ water | 12,500 MW: 1,000 m³ Fuel | 125,000 MW: 10 Uranium Fuel Rods, 12,000 m³ water | 10,000 MW |
| Mk.4 | 7,500 MW: 1,500 Coal, 4,500 m³ water | 25,000 MW: 2,000 m³ Fuel | 250,000 MW: 20 Uranium Fuel Rods, 24,000 m³ water | 20,000 MW |
| Mk.5 | 13,125 MW: 2,625 Coal, 7,875 m³ water | 43,750 MW: 3,500 m³ Fuel | 437,500 MW: 35 Uranium Fuel Rods, 42,000 m³ water | 35,000 MW |
| Mk.6 | 18,750 MW: 3,750 Coal, 11,250 m³ water | 62,500 MW: 5,000 m³ Fuel | 625,000 MW: 50 Uranium Fuel Rods, 60,000 m³ water | 50,000 MW |

The Hyper Geothermal Generator's figure is its average on a normal geyser. A Flux makes and burns up to what a Mk.6 does.

## Power Storage

| | Mk.1 | Mk.2 | Mk.3 | Mk.4 | Mk.5 | Mk.6 | Flux |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Holds (MWh) and charges at (MW) | 1,000 | 2,500 | 5,000 | 10,000 | 17,500 | 25,000 | up to 25,000 |

## Power draw

A machine's draw grows more slowly than its rate (rate to the power 0.6), so bigger machines cost less per item. A Hyperminer Flux at 240,000 a minute draws 2,839 MW, against 45,000 MW for the 1,000 Miner Mk.3s it replaces.

| Machine (MW) | Mk.1 | Mk.2 | Mk.3 | Mk.4 | Mk.5 | Mk.6 | Flux at its most |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Hypersmelter, Hyperconstructor | 55 | 131 | 252 | 383 | 488 | 580 | 879 |
| Hyperassembler | 137 | 323 | 624 | 946 | 1,207 | 1,435 | 2,174 |
| Hyperfoundry | 174 | 409 | 792 | 1,200 | 1,530 | 1,818 | 2,756 |
| Hypermanufacturer | 642 | 1,511 | 2,920 | 4,426 | 5,645 | 6,709 | 10,168 |
| Hyperrefinery | 416 | 979 | 1,893 | 2,869 | 3,659 | 4,349 | 6,591 |
| Hyperpackager | 91 | 215 | 416 | 631 | 805 | 956 | 1,450 |
| Hyperblender | 453 | 1,065 | 2,060 | 3,122 | 3,982 | 4,732 | 7,173 |
| Hyperconverter | 995 | 2,343 | 4,530 | 6,866 | 8,757 | 10,407 | 15,774 |
| Hyper Particle Accelerator, lighter recipes | 1,149 | 2,704 | 5,228 | 7,924 | 10,107 | 12,011 | 18,206 |
| Hyper Particle Accelerator, heavier recipes | 2,297 | 5,409 | 10,456 | 15,849 | 20,214 | 24,022 | 36,411 |
| Hyper Quantum Encoder | 5,888 | 13,863 | 26,800 | 40,620 | 51,808 | 61,569 | 93,321 |
| Hyperminer | 179 | 422 | 815 | 1,236 | 1,576 | 1,873 | 2,839 |
| Hyper Water Extractor, Hyper Water Collector | 80 | 121 | 209 | 362 | 549 | 833 | 833 |
| Hyper Oil Extractor | 159 | 241 | 418 | 725 | 1,099 | 1,665 | 1,665 |
| Hyper Resource Well Pressurizer | 905 | 1,372 | 2,377 | 4,120 | 6,244 | 9,464 | 9,464 |
| Hyper Nitrogen Collector | 597 | 905 | 1,568 | 2,718 | 4,120 | 6,244 | 6,244 |
| Hyper AWESOME Sink | 45 | 107 | 207 | 314 | 400 | 475 | 721 |

The lighter Hyper Particle Accelerator recipes are those for Diamonds and Plutonium Pellets. The heavier ones are Dark Matter Crystals, Ficsonium and Nuclear Pasta. A Flux draws less when you type a lower rate. A full set of Somersloops makes it four times the figure here.

**Power use (%)**, under pause menu > **Mod Savegame Settings**, scales all of these from 0 to 200%. Generators and power storage stay the same. At 0% the machines draw next to nothing, but still need a power line.

## Costs

The **Research and build costs** setting, in the same place, has three choices:

- **Standard:** the [costs in the README](https://github.com/josh-tf/hypermachines#get-started), and the first Blueprint Designer table below. Changes other mods make to them, such as ContentLib patches, are kept.
- **Early game:** parts you can make much sooner, in the Early game tables below.
- **Free:** no parts needed. Research is still done in order.

Both settings are kept in the save and apply straight away, to every player. Dismantling gives back what a building costs at the time, not what you paid. Every machine of a tier costs the same.

### Early game, machines

| Tier | Research (MAM) | Build cost |
| --- | --- | --- |
| Mk.1 | 50 Modular Frame, 50 Motor, 200 Steel Beam | 10 Modular Frame, 10 Motor, 50 Steel Beam |
| Mk.2 | 100 Modular Frame, 100 Motor, 100 Encased Industrial Beam | 15 Modular Frame, 15 Motor, 30 Encased Industrial Beam |
| Mk.3 | 25 Heavy Modular Frame, 100 Motor, 200 Encased Industrial Beam | 5 Heavy Modular Frame, 20 Motor, 50 Encased Industrial Beam |
| Mk.4 | 50 Heavy Modular Frame, 50 Computer, 200 Plastic | 10 Heavy Modular Frame, 10 Computer, 50 Plastic |
| Mk.5 | 50 Heavy Modular Frame, 100 Computer, 200 Alclad Aluminum Sheet | 15 Heavy Modular Frame, 20 Computer, 50 Alclad Aluminum Sheet |
| Mk.6 | 100 Heavy Modular Frame, 100 Computer, 300 Alclad Aluminum Sheet | 20 Heavy Modular Frame, 30 Computer, 100 Alclad Aluminum Sheet |
| Flux | 100 Heavy Modular Frame, 200 Computer, 300 Alclad Aluminum Sheet, 300 Aluminum Casing | 30 Heavy Modular Frame, 40 Computer, 100 Alclad Aluminum Sheet, 100 Aluminum Casing |

### Blueprint Designers

| Designer | Research (MAM) | Build cost |
| --- | --- | --- |
| Large | 10 Neural-Quantum Processor, 20 Fused Modular Frame, 50 Time Crystal | 20 Neural-Quantum Processor, 40 Fused Modular Frame, 100 Time Crystal, 200 Ficsite Trigon |
| Huge | 15 Neural-Quantum Processor, 30 Fused Modular Frame, 75 Time Crystal | 30 Neural-Quantum Processor, 60 Fused Modular Frame, 150 Time Crystal, 300 Ficsite Trigon |
| Giant | 20 Neural-Quantum Processor, 40 Fused Modular Frame, 100 Time Crystal | 40 Neural-Quantum Processor, 80 Fused Modular Frame, 200 Time Crystal, 400 Ficsite Trigon |
| Flux | 30 Neural-Quantum Processor, 60 Fused Modular Frame, 150 Time Crystal | 60 Neural-Quantum Processor, 120 Fused Modular Frame, 300 Time Crystal, 600 Ficsite Trigon |

| Early game | Research (MAM) | Build cost |
| --- | --- | --- |
| Large | 20 Modular Frame, 200 Cable | 30 Modular Frame, 100 Steel Beam, 100 Cable |
| Huge | 30 Modular Frame, 300 Cable | 45 Modular Frame, 150 Steel Beam, 150 Cable |
| Giant | 40 Modular Frame, 400 Cable | 60 Modular Frame, 200 Steel Beam, 200 Cable |
| Flux | 60 Modular Frame, 600 Cable | 90 Modular Frame, 300 Steel Beam, 300 Cable |

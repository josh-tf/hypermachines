// The README / ficsit.app banner, the 1024px logo and the line-ups (every tier, then each group of machines) in docs/media, from render-looks.py's
// transparent renders: blender -b --factory-startup --python scripts/render-looks.py -- <dir> --clear <machine> <tier>,
// trimmed into docs/media/render-<machine><tier>.png. Run: node scripts/make-banner.mjs   (see brand.mjs for what it needs)
import {banner, draw, lineup, logo} from './brand.mjs';
const render = n => `docs/media/render-${n}.png`;
const ink = '#46206B';
const TIER = ['Mk1', 'Mk2', 'Mk3', 'Mk4', 'Mk5', 'Mk6', 'Flux'], TIER_NAME = ['Mk.1', 'Mk.2', 'Mk.3', 'Mk.4', 'Mk.5', 'Mk.6', 'Flux'];
// [machine, tier index, name, what it does]
const cards = (list, size) => lineup(ink, list.map(([machine, t, name, what]) => [render(machine + TIER[t]), `${name} ${TIER_NAME[t]}`, what]), size);
const group = {cell: 270, picture: 165, name: 18, note: 15}, tiers = {cell: 195, picture: 140};
const RATES = ['2,400', '10,000', '30,000', '60,000', '90,000', '120,000', 'up to 240,000'];
await draw({
  'banner.png': banner({name: 'Hypermachines', tagline: 'Additional tiers for every machine and generator', floor: '#CDB8EE', ink,
    models: [[render('HyperNuclearPowerPlantMk6'), 146, 22, 104], [render('HyperrefineryMk4'), 0, 20, 64], [render('HypersmelterMk6'), 214, -4, 62], [render('HyperconstructorFlux'), 50, 0, 116]]}),
  'logo.png': logo([[render('HyperNuclearPowerPlantMk6'), 58, 14, 66], [render('HyperconstructorFlux'), 0, 0, 82]]),
  'lineup-tiers.png': [860, 440, cards(RATES.map((r, t) => ['Hyperconstructor', t, '', `${r} a minute`]), tiers)],
  'lineup-production.png': [860, 520, cards([['Hypersmelter', 0, 'Hypersmelter', '2,400 ingots a minute'], ['Hyperconstructor', 1, 'Hyperconstructor', '10,000 a minute through its busiest belt'],
  ['Hyperassembler', 2, 'Hyperassembler', '30,000 a minute through its busiest belt'], ['Hyperfoundry', 3, 'Hyperfoundry', '60,000 a minute through its busiest belt'],
  ['Hypermanufacturer', 5, 'Hypermanufacturer', '120,000 a minute through its busiest belt']], group)],
  'lineup-fluids.png': [860, 520, cards([['Hyperrefinery', 0, 'Hyperrefinery', '2,400 a minute, or 1,200 m³ on a pipe'], ['Hyperpackager', 1, 'Hyperpackager', '10,000 a minute, or 2,400 m³'],
  ['Hyperblender', 2, 'Hyperblender', '30,000 a minute, or 6,000 m³'], ['Hyperconverter', 3, 'Hyperconverter', '60,000 a minute, or 15,000 m³'],
  ['HyperParticleAccelerator', 4, 'Hyper Particle Accelerator', '90,000 a minute, or 30,000 m³'], ['HyperQuantumEncoder', 6, 'Hyper Quantum Encoder', 'up to 240,000, or 60,000 m³']], group)],
  'lineup-extractors.png': [860, 520, cards([['Hyperminer', 5, 'Hyperminer', '120,000 a minute on a normal node'],
  ['HyperResourceWellPressurizer', 3, 'Hyper Resource Well Pressurizer', '15,000 m³ a minute per extractor'],
  ['HyperOilExtractor', 2, 'Hyper Oil Extractor', '6,000 m³ a minute on a normal node'], ['HyperWaterExtractor', 1, 'Hyper Water Extractor', '2,400 m³ a minute'],
  ['HyperWaterCollector', 2, 'Hyper Water Collector', '6,000 m³ of water a minute, anywhere'], ['HyperNitrogenCollector', 4, 'Hyper Nitrogen Collector', '30,000 m³ of nitrogen a minute, anywhere']], group)],
  'lineup-power.png': [860, 580, cards([['HyperCoalGenerator', 0, 'Hyper Coal Generator', '750 MW, 10× vanilla'], ['HyperFuelGenerator', 2, 'Hyper Fuel Generator', '12,500 MW, 50× vanilla'],
  ['HyperNuclearPowerPlant', 5, 'Hyper Nuclear Power Plant', '625,000 MW, 250× vanilla'], ['HyperGeothermalGenerator', 6, 'Hyper Geothermal Generator', 'the power you type, up to 250×']], {cell: 400, picture: 200})],
  'lineup-sink.png': [860, 460, cards(RATES.map((r, t) => ['HyperAwesomeSink', t, '', `${r} items a minute`]), tiers)],
  'lineup-storage.png': [860, 460, cards(['1,000', '2,500', '5,000', '10,000', '17,500', '25,000', 'up to 25,000'].map((m, t) => ['HyperPowerStorage', t, '', `${m} MWh`]), tiers)],
  // The Blueprint Designers, to scale with each other: the widths are the outer sizes, 10 m of border and the foundations.
  'lineup-designers.png': [860, 360, lineup(ink, [['BlueprintDesignerMk3', 6, 'Vanilla Mk.3'], ['HyperblueprintDesignerLarge', 8, 'Large'], ['HyperblueprintDesignerHuge', 12, 'Huge'], ['HyperblueprintDesignerGiant', 16, 'Giant'], ['HyperblueprintDesignerFlux', 24, 'Flux']]
    .map(([m, n, name]) => { const width = 1.23 * (n * 8 + 10); return [render(m), name, `${n} × ${n} × ${n}`, {width, cell: Math.max(width, 114), kind: 'flat'}]; }), {picture: 260})],
});

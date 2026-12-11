#!/usr/bin/env node
/*
 * Checks that flow.js reproduces the original C++ program's output.
 * Expected values were printed by the C++ build (menu options 1, 2, 3 and 5).
 *   node docs/visualizer/tools/verify.js
 */
'use strict';
const fs = require('fs');
const path = require('path');
const vm = require('vm');
const Flow = require('../flow.js');

const ctx = { window: {} };
vm.runInNewContext(fs.readFileSync(path.join(__dirname, '..', 'datasets.js'), 'utf8'), ctx);
const { portugal, madeira } = ctx.window.DATASETS;

let failures = 0;
function check(label, actual, expected) {
  const ok = JSON.stringify(actual) === JSON.stringify(expected);
  if (!ok) failures++;
  console.log(`${ok ? 'ok  ' : 'FAIL'} ${label}: ${JSON.stringify(actual)}${ok ? '' : ` (expected ${JSON.stringify(expected)})`}`);
}
const fmt = x => Number(x.toPrecision(6)); // C++ cout default precision

function run(ds, opts) {
  const g = Flow.buildGraph(ds, opts);
  const max = Flow.edmondsKarp(g, 'source', 'target');
  return { g, max, results: Flow.cityResults(g, ds.cities.length) };
}

// Portugal (Project1LargeDataSet)
{
  const { g, max, results } = run(portugal);
  check('Portugal max flow', max, 24163);
  check('Portugal flow per city', results.slice(1).map(r => r[0]),
    [52, 515, 110, 1208, 125, 230, 896, 100, 53, 220, 407, 177, 123, 406, 12250, 96, 5650, 200, 780, 100, 135, 330]);
  const deficits = results.map((r, i) => [i, r[1] - r[0]]).filter(([i, d]) => i > 0 && d > 0);
  check('Portugal water deficits', deficits,
    [[3, 50], [5, 27], [8, 22], [10, 93], [13, 35], [17, 674], [20, 68], [21, 26], [22, 67]]);
  const before = Flow.stats(g);
  Flow.balance(g);
  const after = Flow.stats(g);
  check('Portugal balance avg', [fmt(before.avg), fmt(after.avg)], [862.438, 732.774]);
  check('Portugal balance variance', [fmt(before.variance), fmt(after.variance)], [3.51835e6, 3.05218e6]);
  check('Portugal balance max diff', [before.maxDiff, after.maxDiff], [14000, 14000]);
  check('Portugal city flows unchanged by balancing', Flow.cityResults(g, portugal.cities.length), results);

  const r1 = run(portugal, { removedNodes: ['R_1'] });
  const changed = r1.results.map((r, i) => [i, results[i][0], r[0]]).filter(([i, a, b]) => i > 0 && a !== b);
  check('Portugal without R_1 (affected cities)', changed, [[17, 5650, 4650]]);
}

// Madeira (Project1DataSetSmall)
{
  const { g, max } = run(madeira);
  check('Madeira max flow', max, 1643);
  const before = Flow.stats(g);
  Flow.balance(g);
  const after = Flow.stats(g);
  check('Madeira balance avg', [fmt(before.avg), fmt(after.avg)], [173.863, 94.5294]);
  check('Madeira balance variance', [before.variance, after.variance], [53449, 20616]);
  check('Madeira balance max diff', [before.maxDiff, after.maxDiff], [750, 495]);
}

console.log(failures ? `\n${failures} check(s) failed` : '\nall checks passed');
process.exit(failures ? 1 : 0);

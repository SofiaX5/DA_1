/*
 * app.js: UI for the water supply visualizer.
 * All algorithm work happens in flow.js. This file records the algorithm's flow
 * changes once and replays them on the map.
 *
 * Add ?capture to the URL to disable the real-time loop; then drive it with
 * window.viz.tick(ms) (used to record the README media deterministically).
 */
(function () {
  'use strict';

  const SVGNS = 'http://www.w3.org/2000/svg';
  const CAPTURE = new URLSearchParams(location.search).has('capture');
  const $ = id => document.getElementById(id);
  const svg = $('map');

  function el(tag, attrs, parent) {
    const n = document.createElementNS(SVGNS, tag);
    if (attrs) for (const k in attrs) n.setAttribute(k, attrs[k]);
    if (parent) parent.appendChild(n);
    return n;
  }

  // Pipe usage colour: blue (idle) -> cyan -> amber (saturated).
  const STOPS = [[0, [29, 78, 216]], [0.55, [34, 211, 238]], [1, [251, 191, 36]]];
  function usageColor(t) {
    t = Math.max(0, Math.min(1, t));
    for (let i = 1; i < STOPS.length; i++) {
      if (t <= STOPS[i][0]) {
        const [a, ca] = STOPS[i - 1], [b, cb] = STOPS[i];
        const k = (t - a) / (b - a);
        return `rgb(${ca.map((c, j) => Math.round(c + (cb[j] - c) * k)).join(',')})`;
      }
    }
    return 'rgb(251,191,36)';
  }
  const fmt = n => Math.round(n).toLocaleString('en-US');
  const fmtCompact = n => n >= 1e6 ? (n / 1e6).toFixed(2) + 'M' : n >= 1e4 ? (n / 1e3).toFixed(1) + 'k' : fmt(n);

  let S = null; // state for the current dataset
  let mode = 'flow';
  let speed = 1;
  let dash = 0;

  // ------------------------------------------------------------------ setup
  function loadDataset(key) {
    const ds = window.DATASETS[key];
    const layout = ds.layout;
    const vb = layout.viewBox;
    const u = Math.max(vb[2], vb[3]) / 640;

    // Run the real algorithms once and record every flow change.
    const g = Flow.buildGraph(ds);
    const ekSteps = [];
    const maxFlow = Flow.edmondsKarp(g, 'source', 'target', ekSteps);
    const balSteps = [];
    Flow.balance(g, balSteps);

    const edges = g.edges();
    const idx = new Map(edges.map((e, i) => [e.id, i]));
    const findEdge = (a, b) => {
      const v = g.findVertex(a);
      const e = v && v.adj.find(x => x.dest.info === b);
      return e ? idx.get(e.id) : -1;
    };

    const pipes = ds.pipes.map(p => ({
      p, key: Flow.pipeKey(p), fwd: findEdge(p.a, p.b), rev: p.direction ? -1 : findEdge(p.b, p.a),
    }));
    const cityEdge = ds.cities.map(c => findEdge(c.code, 'target'));
    const resEdge = ds.reservoirs.map(r => findEdge('source', r.code));
    const statEdges = edges.map((e, i) => [e, i]).filter(([e]) => e.orig.info !== 'source' && e.dest.info !== 'target')
      .map(([e, i]) => [i, e.weight]);

    const flows = new Float64Array(edges.length);
    const ekFinal = new Float64Array(edges.length);
    for (const st of ekSteps) for (const [id, f] of st.changes) ekFinal[idx.get(id)] = f;

    S = {
      key, ds, layout, u, maxFlow, ekSteps, balSteps, edges, idx, pipes, cityEdge, resEdge, statEdges,
      flows, ekFinal, ekPos: 0, balPos: 0, playing: false, balancing: false, acc: 0, balAcc: 0,
      totalDemand: ds.cities.reduce((s, c) => s + Math.trunc(c.demand), 0),
      maxCap: Math.max(...ds.pipes.map(p => p.capacity)),
      maxDelivery: Math.max(...ds.reservoirs.map(r => r.maxDelivery)),
      maxDemand: Math.max(...ds.cities.map(c => c.demand)),
      route: null,
      whatif: { nodes: new Set(), pipes: new Set(), view: null, affected: new Set() },
      dirty: true,
    };
    S.ekStats = statsFrom(ekFinal);
    S.baseCity = ds.cities.map((c, i) => ekFinal[cityEdge[i]]);

    buildSvg();
    buildCityList();
    setMode(mode === 'whatif' || mode === 'balance' ? mode : 'flow', true);
    render();
  }

  function statsFrom(flows) {
    // Same maths (and int truncations) as Menu::avgDiffereceFlowCapacity / varianceOfDifferences.
    let total = 0, maxDiff = 0;
    const ds = [];
    for (const [i, w] of S ? S.statEdges : []) {
      const d = Math.trunc(w - flows[i]);
      maxDiff = Math.max(maxDiff, d); total += d; ds.push(d);
    }
    const avg = total / ds.length;
    let vt = 0;
    for (const d of ds) vt = Math.trunc(vt + (d - avg) * (d - avg));
    return { avg, variance: Math.trunc(vt / (ds.length - 1)), maxDiff };
  }

  // -------------------------------------------------------------- drawing
  let G = {};
  function buildSvg() {
    const { layout, u, ds } = S;
    svg.innerHTML = '';
    svg.setAttribute('viewBox', layout.viewBox.join(' '));
    const pos = layout.nodes;

    const defs = el('defs', null, svg);
    const f = el('filter', { id: 'glow', x: '-50%', y: '-50%', width: '200%', height: '200%' }, defs);
    el('feGaussianBlur', { stdDeviation: 2.2 * u, result: 'b' }, f);
    const m = el('feMerge', null, f);
    el('feMergeNode', { in: 'b' }, m);
    el('feMergeNode', { in: 'SourceGraphic' }, m);

    el('path', {
      class: 'land', d: 'M' + layout.outline.map(p => p.join(',')).join('L') + 'Z', 'stroke-width': 1.2 * u,
    }, svg);

    const gPipes = el('g', null, svg);
    G.water = el('g', { 'stroke-dasharray': `${2.2 * u} ${5.5 * u}` }, null);
    const gHit = el('g', null, null);
    const capW = c => u * (0.7 + 2.4 * Math.log10(1 + c) / Math.log10(1 + S.maxCap));
    for (const pp of S.pipes) {
      const [x1, y1] = pos[pp.p.a], [x2, y2] = pos[pp.p.b];
      const w = capW(pp.p.capacity);
      pp.w = w;
      pp.coords = [x1, y1, x2, y2];
      pp.base = el('line', { class: 'pipe-base', x1, y1, x2, y2, 'stroke-width': w + 1.2 * u }, gPipes);
      pp.line = el('line', { class: 'pipe-flow', x1, y1, x2, y2, 'stroke-width': w }, gPipes);
      pp.water = el('line', { class: 'pipe-water', x1, y1, x2, y2, 'stroke-width': Math.max(0.45 * u, w * 0.38) }, G.water);
      pp.hit = el('line', { class: 'pipe-hit', x1, y1, x2, y2, 'stroke-width': Math.max(7 * u, w + 4 * u) }, gHit);
      pp.hit.addEventListener('mouseenter', ev => showTip(ev, pipeTip(pp)));
      pp.hit.addEventListener('mousemove', moveTip);
      pp.hit.addEventListener('mouseleave', hideTip);
      pp.hit.addEventListener('click', () => { if (mode === 'whatif') toggleRemoval(pp.key); });
    }
    svg.appendChild(G.water);

    G.route = el('polyline', { class: 'route', 'stroke-width': 2.6 * u, filter: 'url(#glow)', opacity: 0 }, svg);
    svg.appendChild(gHit);

    const gNodes = el('g', null, svg);
    S.resNodes = ds.reservoirs.map((r, i) => {
      const [x, y] = pos[r.code];
      const rad = u * (3.2 + 5.5 * Math.sqrt(r.maxDelivery / S.maxDelivery));
      const g = el('g', { class: 'node res' }, gNodes);
      el('circle', { class: 'res-body', cx: x, cy: y, r: rad, 'stroke-width': 1.1 * u }, g);
      const level = el('circle', { class: 'res-level', cx: x, cy: y, r: 0 }, g);
      const x1 = el('path', { class: 'removed-x', d: cross(x, y, rad * 0.9), 'stroke-width': 1.6 * u, opacity: 0 }, g);
      hookNode(g, r.code, () => resTip(r, i));
      return { g, level, rad, x1, code: r.code };
    });
    S.staNodes = ds.stations.map(s => {
      const [x, y] = pos[s.code];
      const g = el('g', { class: 'node sta' }, gNodes);
      el('circle', { cx: x, cy: y, r: 4 * u, fill: 'transparent' }, g);
      el('circle', { class: 'sta-body', cx: x, cy: y, r: 1.9 * u, 'stroke-width': 0.6 * u }, g);
      const x1 = el('path', { class: 'removed-x', d: cross(x, y, 3.6 * u), 'stroke-width': 1.4 * u, opacity: 0 }, g);
      hookNode(g, s.code, () => `<b>Pumping station ${s.code}</b>`);
      return { g, x1, code: s.code };
    });
    const gLabels = el('g', null, null);
    G.marks = el('g', null, null);
    S.cityNodes = ds.cities.map((c, i) => {
      const [x, y] = pos[c.code];
      const rad = u * (3.4 + 6.2 * Math.sqrt(c.demand / S.maxDemand));
      const sw = 1.7 * u;
      const g = el('g', { class: 'node city' }, gNodes);
      el('circle', { class: 'city-body', cx: x, cy: y, r: rad }, g);
      el('circle', { class: 'city-track', cx: x, cy: y, r: rad, 'stroke-width': sw }, g);
      const ring = el('circle', {
        class: 'city-ring', cx: x, cy: y, r: rad, 'stroke-width': sw, transform: `rotate(-90 ${x} ${y})`,
        'stroke-dasharray': `0 ${2 * Math.PI * rad}`,
      }, g);
      const right = !(S.layout.labelLeft || []).includes(c.code);
      const label = el('text', {
        class: 'city-label', x: right ? x + rad + 2.2 * u : x - rad - 2.2 * u, y: y + 2.4 * u,
        'font-size': 6.4 * u, 'stroke-width': 2.2 * u, 'text-anchor': right ? 'start' : 'end',
      }, gLabels);
      label.textContent = c.name;
      hookNode(g, c.code, () => cityTip(c, i));
      return { g, ring, rad, label, x, y };
    });
    svg.appendChild(G.marks);
    svg.appendChild(gLabels);
  }

  function cross(x, y, r) {
    return `M${x - r},${y - r}L${x + r},${y + r}M${x + r},${y - r}L${x - r},${y + r}`;
  }

  function hookNode(g, code, tip) {
    g.addEventListener('mouseenter', ev => showTip(ev, tip()));
    g.addEventListener('mousemove', moveTip);
    g.addEventListener('mouseleave', hideTip);
    g.addEventListener('click', () => {
      if (mode === 'whatif' && code[0] !== 'C') toggleRemoval(code);
    });
  }

  // ---------------------------------------------------------------- views
  /** What the map currently shows: per-pipe net flow, per-city inflow, per-reservoir outflow. */
  function currentView() {
    if (mode === 'whatif' && S.whatif.view) return S.whatif.view;
    const f = S.flows;
    return {
      pipe: S.pipes.map(pp => (pp.fwd >= 0 ? f[pp.fwd] : 0) - (pp.rev >= 0 ? f[pp.rev] : 0)),
      city: S.cityEdge.map(i => f[i]),
      res: S.resEdge.map(i => f[i]),
    };
  }

  function whatifView() {
    const { ds, whatif } = S;
    const g = Flow.buildGraph(ds, { removedNodes: [...whatif.nodes], removedPipes: whatif.pipes });
    Flow.edmondsKarp(g, 'source', 'target');
    const fl = (a, b) => {
      const v = g.findVertex(a);
      const e = v && v.adj.find(x => x.dest.info === b);
      return e ? e.flow : 0;
    };
    return {
      pipe: S.pipes.map(pp => whatif.pipes.has(pp.key) ? 0 : fl(pp.p.a, pp.p.b) - (pp.p.direction ? 0 : fl(pp.p.b, pp.p.a))),
      city: ds.cities.map(c => fl(c.code, 'target')),
      res: ds.reservoirs.map(r => fl('source', r.code)),
    };
  }

  function render() {
    S.dirty = false;
    const view = currentView();
    const { u } = S;

    S.pipes.forEach((pp, i) => {
      const net = view.pipe[i];
      const t = Math.abs(net) / pp.p.capacity;
      const removed = mode === 'whatif' && S.whatif.pipes.has(pp.key);
      pp.line.setAttribute('stroke', t > 1e-9 ? usageColor(t) : 'transparent');
      pp.line.classList.toggle('pipe-removed', removed);
      pp.base.classList.toggle('pipe-removed', removed);
      pp.base.setAttribute('stroke-dasharray', removed ? `${2 * u} ${2 * u}` : 'none');
      const [x1, y1, x2, y2] = pp.coords;
      const fwd = net >= 0;
      pp.water.setAttribute('x1', fwd ? x1 : x2); pp.water.setAttribute('y1', fwd ? y1 : y2);
      pp.water.setAttribute('x2', fwd ? x2 : x1); pp.water.setAttribute('y2', fwd ? y2 : y1);
      pp.water.setAttribute('opacity', t > 1e-9 && !removed ? 0.35 + 0.5 * t : 0);
    });

    S.resNodes.forEach((n, i) => {
      const r = S.ds.reservoirs[i];
      const used = Math.min(1, view.res[i] / r.maxDelivery);
      n.level.setAttribute('r', n.rad * Math.sqrt(used) * 0.85);
      const removed = mode === 'whatif' && S.whatif.nodes.has(n.code);
      n.g.classList.toggle('removed', removed);
      n.x1.setAttribute('opacity', removed ? 1 : 0);
    });
    S.staNodes.forEach(n => {
      const removed = mode === 'whatif' && S.whatif.nodes.has(n.code);
      n.g.classList.toggle('removed', removed);
      n.x1.setAttribute('opacity', removed ? 1 : 0);
    });

    const ekDone = S.ekPos >= S.ekSteps.length;
    S.cityNodes.forEach((n, i) => {
      const c = S.ds.cities[i];
      const ratio = Math.min(1, view.city[i] / Math.trunc(c.demand));
      const C = 2 * Math.PI * n.rad;
      n.ring.setAttribute('stroke-dasharray', `${C * ratio} ${C}`);
      const short = (ekDone || mode === 'whatif') && ratio < 0.9995;
      n.ring.classList.toggle('short', short);
      n.label.classList.toggle('short', short);
    });

    // marks: pulsing rings around affected cities in what-if mode
    G.marks.innerHTML = '';
    if (mode === 'whatif') {
      S.whatif.affected.forEach(i => {
        const n = S.cityNodes[i];
        n.pulse = el('circle', { class: 'pulse', cx: n.x, cy: n.y, r: n.rad + 3 * u, 'stroke-width': 1.3 * u }, G.marks);
      });
    }

    // panel numbers
    const delivered = view.city.reduce((a, b) => a + b, 0);
    $('totalFlow').textContent = fmt(delivered);
    $('totalDemand').textContent = fmt(S.totalDemand);
    $('flowBar').style.width = (100 * delivered / S.totalDemand) + '%';
    renderCityList(view);
    if (mode === 'balance') renderStats();
  }

  // ------------------------------------------------------------ city list
  function buildCityList() {
    const ol = $('cityList');
    ol.innerHTML = '';
    S.cityRows = S.ds.cities.map(c => {
      const li = document.createElement('li');
      li.innerHTML = `<span class="c-name"></span><span class="c-bar"><i></i></span><span class="c-num"></span>`;
      li.querySelector('.c-name').textContent = c.name;
      ol.appendChild(li);
      return li;
    });
  }

  function renderCityList(view) {
    const ekDone = S.ekPos >= S.ekSteps.length;
    const wi = mode === 'whatif';
    $('citiesTitle').textContent = wi ? 'Cities after the change' : 'Cities';
    $('citiesHint').textContent = wi ? 'before → after / demand' : 'flow / demand (m³/s)';
    S.ds.cities.forEach((c, i) => {
      const li = S.cityRows[i];
      const dem = Math.trunc(c.demand);
      const f = view.city[i];
      li.querySelector('.c-bar i').style.width = Math.min(100, 100 * f / dem) + '%';
      const short = (ekDone || wi) && f < dem - 1e-6;
      li.classList.toggle('short', short);
      const affected = wi && S.whatif.affected.has(i);
      li.classList.toggle('affected', affected);
      li.querySelector('.c-num').innerHTML = affected
        ? `<s>${fmt(S.baseCity[i])} →</s> ${fmt(f)} / ${fmt(dem)}`
        : `${fmt(f)} / ${fmt(dem)}`;
    });
  }

  function renderStats() {
    const now = statsFrom(S.flows);
    const before = S.ekStats;
    $('sAvg').textContent = now.avg.toFixed(1);
    $('sVar').textContent = fmtCompact(now.variance);
    $('sMax').textContent = fmt(now.maxDiff);
    const delta = (a, b, f) => S.balPos > 0 ? `was ${f(a)}` : '';
    $('sAvg0').textContent = delta(before.avg, now.avg, x => x.toFixed(1));
    $('sVar0').textContent = delta(before.variance, now.variance, fmtCompact);
    $('sMax0').textContent = delta(before.maxDiff, now.maxDiff, fmt);
    $('balBar').style.width = (100 * S.balPos / S.balSteps.length) + '%';
  }

  // -------------------------------------------------------------- tooltip
  const tip = $('tooltip');
  function showTip(ev, html) { tip.innerHTML = html; tip.hidden = false; moveTip(ev); }
  function moveTip(ev) {
    const r = svg.getBoundingClientRect();
    let x = ev.clientX - r.left + 14, y = ev.clientY - r.top + 14;
    if (x + 250 > r.width) x -= 270;
    tip.style.left = x + 'px'; tip.style.top = y + 'px';
  }
  function hideTip() { tip.hidden = true; }
  function resTip(r, i) {
    const out = currentView().res[i];
    return `<b>${r.name}</b> <span class="t-muted">${r.code}</span><br>${r.municipality}<br>`
      + `Delivering ${fmt(out)} of ${fmt(r.maxDelivery)} m³/s`;
  }
  function cityTip(c, i) {
    const f = currentView().city[i];
    const dem = Math.trunc(c.demand);
    const def = dem - f;
    return `<b>${c.name}</b> <span class="t-muted">${c.code}</span><br>Population ${fmt(c.population)}<br>`
      + `Receives ${fmt(f)} of ${fmt(dem)} m³/s${def > 0.5 ? `<br><span style="color:#fca5a5">Deficit ${fmt(def)} m³/s</span>` : ''}`;
  }
  function pipeTip(pp) {
    const i = S.pipes.indexOf(pp);
    const f = Math.abs(currentView().pipe[i]);
    return `<b>${pp.p.a} ${pp.p.direction ? '→' : '↔'} ${pp.p.b}</b><br>`
      + `Flow ${fmt(f)} of ${fmt(pp.p.capacity)} m³/s (${Math.round(100 * f / pp.p.capacity)}%)`;
  }

  // ---------------------------------------------------------- algorithms
  function applyChanges(changes) { for (const [id, f] of changes) S.flows[S.idx.get(id)] = f; }

  function ekStep() {
    if (S.ekPos >= S.ekSteps.length) return false;
    const st = S.ekSteps[S.ekPos++];
    applyChanges(st.changes);
    showRoute(st.path, 900);
    const p = st.path.filter(c => c !== 'source' && c !== 'target');
    $('stepLog').innerHTML = `Path ${S.ekPos}/${S.ekSteps.length}: <b>+${fmt(st.amount)} m³/s</b><br>${p.join(' → ')}`;
    if (S.ekPos === S.ekSteps.length) {
      const short = S.ds.cities.filter((c, i) => S.flows[S.cityEdge[i]] < Math.trunc(c.demand)).length;
      $('stepLog').innerHTML += `<br>No augmenting path left: max flow = <b>${fmt(S.maxFlow)} m³/s</b>. ${short} cities fall short.`;
    }
    S.dirty = true;
    return true;
  }

  function finishEk() {
    while (S.ekPos < S.ekSteps.length) {
      const st = S.ekSteps[S.ekPos++];
      applyChanges(st.changes);
    }
    S.playing = false;
    $('stepLog').innerHTML = `${S.ekSteps.length} augmenting paths: max flow = <b>${fmt(S.maxFlow)} m³/s</b>.`;
    S.dirty = true;
    syncButtons();
  }

  function resetAll() {
    S.flows.fill(0);
    S.ekPos = 0; S.balPos = 0; S.playing = false; S.balancing = false; S.acc = 0; S.balAcc = 0; S.route = null;
    $('stepLog').textContent = 'Press play to start.';
    $('balLog').textContent = 'Spare capacity = capacity − flow, per pipe. Lower variance means a more even load.';
    S.dirty = true;
    syncButtons();
  }

  function resetBalance() {
    S.flows.set(S.ekFinal);
    S.balPos = 0; S.balancing = false; S.balAcc = 0;
    $('balLog').textContent = 'Spare capacity = capacity − flow, per pipe. Lower variance means a more even load.';
    S.dirty = true;
    syncButtons();
  }

  function balanceStep(n) {
    let last = null;
    for (let k = 0; k < n && S.balPos < S.balSteps.length; k++) {
      last = S.balSteps[S.balPos++];
      applyChanges(last.changes);
    }
    if (last) {
      showRoute(last.path, 350);
      $('balLog').innerHTML = `Move ${fmt(S.balPos)}/${fmt(S.balSteps.length)}: half of ${last.from}→${last.to} rerouted via<br>${last.path.join(' → ')}`;
    }
    if (S.balPos >= S.balSteps.length) {
      S.balancing = false;
      const a = S.ekStats, b = statsFrom(S.flows);
      $('balLog').innerHTML = `Done: ${fmt(S.balSteps.length)} reroutes. Variance of spare capacity <b>−${Math.round(100 * (1 - b.variance / a.variance))}%</b>, every city still gets the same flow.`;
      syncButtons();
    }
    S.dirty = true;
  }

  function showRoute(path, life) {
    const pos = S.layout.nodes;
    const pts = path.filter(c => pos[c]).map(c => pos[c].join(','));
    G.route.setAttribute('points', pts.join(' '));
    S.route = { life, max: life };
  }

  function toggleRemoval(key) {
    const w = S.whatif;
    const set = key.includes('|') ? w.pipes : w.nodes;
    if (set.has(key)) set.delete(key); else set.add(key);
    recomputeWhatif();
  }

  function recomputeWhatif() {
    const w = S.whatif;
    w.view = whatifView();
    w.affected = new Set();
    w.view.city.forEach((f, i) => { if (Math.abs(f - S.baseCity[i]) > 1e-6) w.affected.add(i); });
    const chips = $('removedList');
    chips.innerHTML = '';
    const items = [...w.nodes].map(c => [c, c[0] === 'R' ? `Reservoir ${c}` : `Station ${c}`])
      .concat([...w.pipes].map(k => [k, `Pipe ${k.replace('|', '→')}`]));
    if (!items.length) chips.innerHTML = '<span class="muted">Nothing removed yet.</span>';
    for (const [key, label] of items) {
      const b = document.createElement('button');
      b.className = 'chip'; b.textContent = label + ' ✕'; b.title = 'Put back in service';
      b.onclick = () => toggleRemoval(key);
      chips.appendChild(b);
    }
    if (items.length) {
      const s = document.createElement('span');
      s.className = 'muted';
      s.style.width = '100%';
      const lost = S.baseCity.reduce((a, b) => a + b, 0) - w.view.city.reduce((a, b) => a + b, 0);
      s.textContent = w.affected.size
        ? `${w.affected.size} ${w.affected.size === 1 ? 'city' : 'cities'} affected · ${fmt(lost)} m³/s less delivered`
        : 'No city is affected: the network reroutes around it.';
      chips.appendChild(s);
    }
    S.dirty = true;
  }

  // ---------------------------------------------------------------- modes
  function setMode(m, silent) {
    mode = m;
    document.querySelectorAll('.tabs button').forEach(b => b.classList.toggle('on', b.dataset.tab === m));
    document.querySelectorAll('.tab-body').forEach(b => { b.hidden = b.dataset.body !== m; });
    document.querySelector('.app').classList.toggle('whatif', m === 'whatif');
    if (m !== 'flow') { S.playing = false; if (S.ekPos < S.ekSteps.length) finishEk(); }
    if (m !== 'balance') S.balancing = false;
    if (m === 'whatif') recomputeWhatif();
    S.dirty = true;
    syncButtons();
    if (!silent) render();
  }

  function syncButtons() {
    const done = S.ekPos >= S.ekSteps.length;
    $('play').textContent = S.playing ? 'Pause' : (done ? 'Replay' : (S.ekPos ? 'Resume' : 'Play'));
    $('step').disabled = done;
    $('finish').disabled = done;
    $('balRun').textContent = S.balancing ? 'Pause' : (S.balPos >= S.balSteps.length ? 'Balanced' : (S.balPos ? 'Resume' : 'Run balancing'));
    $('balRun').disabled = S.balPos >= S.balSteps.length;
  }

  // ------------------------------------------------------------------ loop
  function tick(dt) {
    if (!S) return;
    dash -= dt * 0.018 * S.u;
    G.water.setAttribute('stroke-dashoffset', dash.toFixed(2));

    if (S.playing) {
      const interval = (S.key === 'portugal' ? 230 : 420) / speed;
      S.acc += dt;
      while (S.acc >= interval && S.playing) {
        S.acc -= interval;
        if (!ekStep()) S.playing = false;
      }
      if (S.ekPos >= S.ekSteps.length) { S.playing = false; syncButtons(); }
    }
    if (S.balancing) {
      S.balAcc += dt * speed * S.balSteps.length / 7000; // full replay in ~7 s
      const n = Math.floor(S.balAcc);
      if (n > 0) { S.balAcc -= n; balanceStep(n); }
    }
    if (S.route) {
      S.route.life -= dt;
      G.route.setAttribute('opacity', Math.max(0, S.route.life / S.route.max));
      if (S.route.life <= 0) S.route = null;
    }
    if (mode === 'whatif' && S.whatif.affected.size) {
      const t = clock / 1000;
      S.whatif.affected.forEach(i => {
        const n = S.cityNodes[i];
        if (!n.pulse) return;
        const k = (t * 0.8) % 1;
        n.pulse.setAttribute('r', n.rad + (2 + 9 * k) * S.u);
        n.pulse.setAttribute('opacity', 1 - k);
      });
    }
    if (S.dirty) render();
  }

  let clock = 0;
  function advance(dt) { clock += dt; tick(dt); }

  // -------------------------------------------------------------- wiring
  document.querySelectorAll('.seg button').forEach(b => b.addEventListener('click', () => {
    document.querySelectorAll('.seg button').forEach(x => x.classList.toggle('on', x === b));
    loadDataset(b.dataset.ds);
  }));
  document.querySelectorAll('.tabs button').forEach(b => b.addEventListener('click', () => setMode(b.dataset.tab)));
  $('play').onclick = () => {
    if (S.ekPos >= S.ekSteps.length) resetAll();
    S.playing = !S.playing;
    S.acc = 0;
    if (S.playing) ekStep(); // first step right away
    syncButtons();
  };
  $('step').onclick = () => { S.playing = false; ekStep(); syncButtons(); };
  $('finish').onclick = finishEk;
  $('reset').onclick = resetAll;
  $('speed').oninput = e => { speed = Number(e.target.value); };
  $('balRun').onclick = () => {
    if (S.ekPos < S.ekSteps.length) finishEk();
    if (S.balPos === 0) S.flows.set(S.ekFinal);
    S.balancing = !S.balancing;
    syncButtons();
  };
  $('balReset').onclick = resetBalance;
  $('wiReset').onclick = () => { S.whatif.nodes.clear(); S.whatif.pipes.clear(); recomputeWhatif(); };

  // Scripting hooks (used for capturing media; handy in the console too).
  window.viz = {
    load: key => document.querySelector(`.seg button[data-ds="${key}"]`).click(),
    mode: m => setMode(m),
    play: () => { if (!S.playing) $('play').click(); },
    finish: finishEk,
    reset: resetAll,
    balance: () => { if (!S.balancing) $('balRun').click(); },
    toggle: toggleRemoval,
    speed: s => { speed = s; $('speed').value = s; },
    tick: advance,
    get state() { return { mode, ekPos: S.ekPos, ekTotal: S.ekSteps.length, balPos: S.balPos, balTotal: S.balSteps.length, maxFlow: S.maxFlow }; },
  };

  loadDataset('portugal');
  if (!CAPTURE) {
    let last = performance.now();
    const loop = now => { advance(Math.min(100, now - last)); last = now; requestAnimationFrame(loop); };
    requestAnimationFrame(loop);
  }
})();

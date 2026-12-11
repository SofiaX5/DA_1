/*
 * flow.js: a faithful JavaScript port of the project's C++ algorithms
 * (DataStructures/Graph.h + Menu.cpp), used by the visualizer.
 *
 * It keeps the C++ behaviour on purpose: same vertex and edge insertion order,
 * same BFS order, same integer truncations. That way the page shows exactly the
 * numbers the original program prints (e.g. max flow 24163 on the Portugal dataset).
 *
 * Every flow change can be recorded so the UI can replay the algorithms step by step.
 */
(function (root) {
  'use strict';

  // ---------------------------------------------------------------- Graph (Graph.h)
  let edgeSeq = 0;

  class Vertex {
    constructor(info) {
      this.info = info;
      this.adj = [];
      this.incoming = [];
      this.visited = false;
      this.path = null;
      this.removed = false;
    }
    addEdge(dest, w) {
      const e = new Edge(this, dest, w);
      this.adj.push(e);
      dest.incoming.push(e);
      return e;
    }
    // Vertex<T>::removeEdge: removes every outgoing edge to `info`
    removeEdge(info) {
      let removed = false;
      for (let i = 0; i < this.adj.length;) {
        const e = this.adj[i];
        if (e.dest.info === info) {
          this.adj.splice(i, 1);
          const inc = e.dest.incoming;
          for (let j = 0; j < inc.length;) {
            if (inc[j].orig.info === this.info) inc.splice(j, 1); else j++;
          }
          removed = true;
        } else i++;
      }
      return removed;
    }
  }

  class Edge {
    constructor(orig, dest, w) {
      this.id = edgeSeq++;
      this.orig = orig;
      this.dest = dest;
      this.weight = w;
      this.flow = 0;
    }
  }

  class Graph {
    constructor() {
      this.vertexSet = [];
      this.index = new Map();
      this.recorder = null; // optional: (edge, newFlow) => void
    }
    findVertex(info) { return this.index.get(info) || null; }
    addVertex(info) {
      if (this.index.has(info)) return false;
      const v = new Vertex(info);
      this.vertexSet.push(v);
      this.index.set(info, v);
      return true;
    }
    addEdge(a, b, w) {
      const v1 = this.findVertex(a), v2 = this.findVertex(b);
      if (!v1 || !v2) return false;
      v1.addEdge(v2, w);
      return true;
    }
    addBidirectionalEdge(a, b, w) {
      const v1 = this.findVertex(a), v2 = this.findVertex(b);
      if (!v1 || !v2) return false;
      v1.addEdge(v2, w);
      v2.addEdge(v1, w);
      return true;
    }
    removeEdge(a, b) {
      const v = this.findVertex(a);
      return v ? v.removeEdge(b) : false;
    }
    setFlow(e, f) {
      e.flow = f;
      if (this.recorder) this.recorder(e, f);
    }
    edges() {
      const out = [];
      for (const v of this.vertexSet) for (const e of v.adj) out.push(e);
      return out;
    }
  }

  // ------------------------------------------------------- Loading (Data.cpp + addSuper)
  /**
   * Builds the graph exactly like Data::load* followed by Menu::addSuper.
   * ds = { reservoirs:[{code,maxDelivery}], stations:[{code}], cities:[{code,demand}],
   *        pipes:[{a,b,capacity,direction}] }
   */
  function buildGraph(ds, opts) {
    opts = opts || {};
    const g = new Graph();
    for (const r of ds.reservoirs) g.addVertex(r.code);
    for (const s of ds.stations) g.addVertex(s.code);
    for (const c of ds.cities) g.addVertex(c.code);
    const removedPipes = opts.removedPipes || new Set();
    for (const p of ds.pipes) {
      if (removedPipes.has(pipeKey(p))) continue;
      if (p.direction) g.addEdge(p.a, p.b, p.capacity);
      else g.addBidirectionalEdge(p.a, p.b, p.capacity);
    }
    // Menu::addSuper
    const resById = new Map(ds.reservoirs.map(r => [r.code, r]));
    const cityById = new Map(ds.cities.map(c => [c.code, c]));
    g.addVertex('source');
    g.addVertex('target');
    for (const v of g.vertexSet.slice()) {
      if (v.info[0] === 'R') g.addEdge('source', v.info, resById.get(v.info).maxDelivery);
      else if (v.info[0] === 'C') g.addEdge(v.info, 'target', Math.trunc(cityById.get(v.info).demand));
    }
    for (const code of (opts.removedNodes || [])) {
      const v = g.findVertex(code);
      if (v) v.removed = true;
    }
    return g;
  }

  function pipeKey(p) { return p.a + '|' + p.b; }

  // ------------------------------------------------------------ Edmonds-Karp (Menu.cpp)
  function testAndVisit(q, e, w, residual) {
    if (!w.visited && residual > 0) {
      w.visited = true;
      w.path = e;
      q.push(w);
    }
  }

  function findAugmentingPath(g, s, t) {
    for (const v of g.vertexSet) v.visited = false;
    s.visited = true;
    const q = [s];
    let head = 0;
    while (head < q.length && !t.visited) {
      const v = q[head++];
      if (v.removed) continue;
      for (const e of v.adj) testAndVisit(q, e, e.dest, e.weight - e.flow);
      for (const e of v.incoming) testAndVisit(q, e, e.orig, e.flow);
    }
    return t.visited;
  }

  function findMinResidualAlongPath(s, t) {
    let f = Infinity;
    for (let v = t; v !== s;) {
      const e = v.path;
      if (e.dest === v) { f = Math.min(f, e.weight - e.flow); v = e.orig; }
      else { f = Math.min(f, e.flow); v = e.dest; }
    }
    return f;
  }

  function augmentFlowAlongPath(g, s, t, f) {
    for (let v = t; v !== s;) {
      const e = v.path;
      if (e.dest === v) { g.setFlow(e, e.flow + f); v = e.orig; }
      else { g.setFlow(e, e.flow - f); v = e.dest; }
    }
  }

  /** Returns the vertex codes of the current path pointers from s to t. */
  function pathVertices(s, t) {
    const out = [t.info];
    for (let v = t, guard = 0; v !== s && guard < 10000; guard++) {
      const e = v.path;
      v = e.dest === v ? e.orig : e.dest;
      out.push(v.info);
    }
    return out.reverse();
  }

  /**
   * Menu::edmondsKarp. If `steps` is an array, one entry per augmenting path is
   * pushed: { path:[codes], amount, changes:[[edgeId, newFlow], ...] }.
   */
  function edmondsKarp(g, source, target, steps) {
    let total = 0;
    for (const e of g.edges()) e.flow = 0; // clearFlowGraph
    const t = g.findVertex(target), s = g.findVertex(source);
    while (findAugmentingPath(g, s, t)) {
      const f = findMinResidualAlongPath(s, t);
      total += f;
      if (steps) {
        const changes = [];
        g.recorder = (e, nf) => changes.push([e.id, nf]);
        const path = pathVertices(s, t);
        augmentFlowAlongPath(g, s, t, f);
        g.recorder = null;
        steps.push({ path, amount: f, changes });
      } else {
        augmentFlowAlongPath(g, s, t, f);
      }
    }
    return total;
  }

  /** Menu::saveResults: per-city [flow, demand], indexed by city number (index 0 unused). */
  function cityResults(g, cityCount) {
    const results = [];
    for (let i = 0; i < cityCount + 1; i++) results.push([0, 0]);
    for (const v of g.vertexSet) {
      if (v.info[0] !== 'C') continue;
      for (const e of v.adj) {
        if (e.dest.info === 'target') results[numCity(v.info)] = [Math.trunc(e.flow), Math.trunc(e.weight)];
      }
    }
    return results;
  }

  function numCity(s) { return parseInt(s.slice(2), 10); }

  // ------------------------------------------------------------- Balancing (Menu.cpp)
  function isCycle(s, t) {
    if (s === t) return true;
    while (s.path !== null && s.info[0] !== 'R') {
      if (s.path.orig === t) return true;
      s = s.path.orig;
    }
    return false;
  }

  /** Menu::reweightEdge: BFS for longer routes that can hold `flow` more water. */
  function reweightEdge(g, s, flow) {
    for (const v of g.vertexSet) { v.visited = false; v.path = null; }
    s.visited = true;
    const q = [s];
    let head = 0;
    while (head < q.length) {
      const v = q[head++];
      for (const e of v.adj) {
        const d = e.dest;
        const residual = Math.trunc(e.weight - e.flow);
        if (residual < flow || isCycle(v, d) || d.info[0] === 'C') continue;
        d.path = e;
        q.push(d);
      }
    }
  }

  /**
   * Menu::balance: while it keeps improving, move half of a pipe's flow onto a longer
   * route with spare capacity. If `steps` is an array, each move is pushed as
   * { from, to, path:[codes], amount, changes }.
   */
  function balance(g, steps) {
    let change = true;
    let rounds = 0;
    while (change) {
      change = false;
      rounds++;
      for (const v of g.vertexSet) {
        if (v.info === 'source' || v.info === 'target' || v.info[0] === 'C') continue;
        for (const e of v.adj.slice()) {
          if (e.flow === 0) continue;
          reweightEdge(g, v, Math.trunc(e.flow));
          if (e.dest.path !== null && e.dest.path !== e) {
            let rec = null;
            if (steps) {
              rec = { from: v.info, to: e.dest.info, path: pathVertices(v, e.dest), amount: e.flow / 2, changes: [] };
              g.recorder = (ed, nf) => rec.changes.push([ed.id, nf]);
            }
            augmentFlowAlongPath(g, v, e.dest, e.flow / 2);
            g.setFlow(e, e.flow / 2);
            if (steps) { g.recorder = null; steps.push(rec); }
            change = true;
          }
        }
      }
    }
    return rounds;
  }

  // ------------------------------------------------------- Statistics (Menu.cpp)
  /** avgDiffereceFlowCapacity + varianceOfDifferences, with the C++ int truncations. */
  function stats(g) {
    let total = 0, c = 0, maxDiff = 0;
    const diffs = [];
    for (const v of g.vertexSet) {
      for (const e of v.adj) {
        if (v.info === 'source' || e.dest.info === 'target') continue;
        const d = Math.trunc(e.weight - e.flow);
        maxDiff = Math.max(maxDiff, d);
        total += d;
        c++;
        diffs.push(d);
      }
    }
    const avg = total / c;
    let vt = 0; // `int total` in C++
    for (const d of diffs) vt = Math.trunc(vt + (d - avg) * (d - avg));
    const variance = Math.trunc(vt / (c - 1)); // int / int
    return { avg, variance, maxDiff };
  }

  const api = {
    Graph, buildGraph, pipeKey, edmondsKarp, cityResults, numCity, balance, stats,
  };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.Flow = api;
})(this);

// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaInlandPerilGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Peril no', 'Inland ref', 'Quantity', 'Remarks', 'Deductible amount', 'Rate pct'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.perilNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.ratePct ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaInlandPerilWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandPerilWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


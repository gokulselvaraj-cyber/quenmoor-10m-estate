// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ReinsuranceExclusionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Exclusion no', 'Reinsurance ref', 'Remarks', 'Lien flag', 'Treaty ref', 'Contact email'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.exclusionNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.contactEmail ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isReinsuranceExclusionWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceExclusionWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceExclusionWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class TransitBordereauGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Bordereau no', 'Transit ref', 'Treaty ref', 'Remarks', 'Reserve amount', 'Insured name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.bordereauNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.insuredName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isTransitBordereauWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitBordereauWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the transit ref of a transit bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTransitRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


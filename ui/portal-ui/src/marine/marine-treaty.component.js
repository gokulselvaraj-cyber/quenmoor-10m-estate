// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class MarineTreatyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Treaty no', 'Marine ref', 'Remarks', 'Priority', 'Net amount', 'Sum insured'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.treatyNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.netAmount ?? ''}</td><td>${r.sumInsured ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the sum insured of a marine treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSumInsured(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isMarineTreatyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class InlandReconciliationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reconciliation no', 'Inland ref', 'Reserve amount', 'Contact email', 'Status code', 'Net amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reconciliationNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.netAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the inland ref of a inland reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInlandRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the inland ref of a inland reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInlandRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isInlandReconciliationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


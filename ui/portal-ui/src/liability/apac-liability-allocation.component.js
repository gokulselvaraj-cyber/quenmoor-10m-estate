// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacLiabilityAllocationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Allocation no', 'Liability ref', 'Reserve amount', 'Gross weight kg', 'Peril code', 'Created ts'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.allocationNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.createdTs ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the contact email of a apac liability allocation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the currency code of a apac liability allocation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


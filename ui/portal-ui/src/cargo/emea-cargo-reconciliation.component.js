// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaCargoReconciliationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reconciliation no', 'Cargo ref', 'Rate pct', 'Expiry date', 'Lien flag', 'Priority'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reconciliationNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.priority ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the reserve amount of a emea cargo reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isEmeaCargoReconciliationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


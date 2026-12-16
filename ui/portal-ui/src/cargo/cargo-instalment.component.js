// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class CargoInstalmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Instalment no', 'Cargo ref', 'Cargo class', 'Cancelled flag', 'Settlement date', 'Expiry date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.instalmentNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.expiryDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the quantity of a cargo instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the instalment no of a cargo instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInstalmentNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


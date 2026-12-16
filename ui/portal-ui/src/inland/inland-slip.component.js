// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class InlandSlipGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Slip no', 'Inland ref', 'Tax amount', 'Net amount', 'Cargo class', 'Port of discharge'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.slipNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.netAmount ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.portOfDischarge ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the slip no of a inland slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSlipNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isInlandSlipWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the approved flag of a inland slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatApprovedFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the approved flag of a inland slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatApprovedFlag2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}


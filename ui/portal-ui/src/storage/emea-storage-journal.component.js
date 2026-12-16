// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaStorageJournalGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Journal no', 'Storage ref', 'Vessel name', 'Priority', 'Tax amount', 'Insured name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.journalNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.insuredName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaStorageJournalWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageJournalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the line count of a emea storage journal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


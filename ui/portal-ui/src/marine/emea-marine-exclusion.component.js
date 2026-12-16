// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaMarineExclusionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Exclusion no', 'Marine ref', 'Remarks', 'Surveyor ref', 'Currency code', 'Reserve amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.exclusionNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.reserveAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the currency code of a emea marine exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaMarineExclusionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the broker ref of a emea marine exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


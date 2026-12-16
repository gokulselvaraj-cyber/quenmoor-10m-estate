// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacTransitRecoveryGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Recovery no', 'Transit ref', 'Port of loading', 'Surveyor ref', 'Gross amount', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.recoveryNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the expiry date of a apac transit recovery for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the expiry date of a apac transit recovery for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isApacTransitRecoveryWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


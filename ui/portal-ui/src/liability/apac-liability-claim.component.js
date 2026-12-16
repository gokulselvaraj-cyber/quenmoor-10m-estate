// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacLiabilityClaimGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Claim no', 'Liability ref', 'Status code', 'Contact email', 'Broker ref', 'Lien flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.claimNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.lienFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacLiabilityClaimWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the currency code of a apac liability claim for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the lien flag of a apac liability claim for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the lien flag of a apac liability claim for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}


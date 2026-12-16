// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacOffshoreCancellationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Cancellation no', 'Offshore ref', 'Currency code', 'Settlement date', 'Contact email', 'Lien flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.cancellationNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.lienFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the gross weight kg of a apac offshore cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the contact email of a apac offshore cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacOffshoreCancellationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the cancellation no of a apac offshore cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancellationNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


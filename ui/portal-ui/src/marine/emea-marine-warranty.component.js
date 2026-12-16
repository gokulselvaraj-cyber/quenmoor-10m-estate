// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaMarineWarrantyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Warranty no', 'Marine ref', 'Created ts', 'Tax amount', 'Effective date', 'Quantity'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.warrantyNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.effectiveDate ?? ''}</td><td>${r.quantity ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the status code of a emea marine warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaMarineWarrantyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the tax amount of a emea marine warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


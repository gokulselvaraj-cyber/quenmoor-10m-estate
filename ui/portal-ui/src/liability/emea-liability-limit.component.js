// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaLiabilityLimitGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Limit no', 'Liability ref', 'Line count', 'Expiry date', 'Lien flag', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.limitNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaLiabilityLimitWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the expiry date of a emea liability limit for display.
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
 * Formats the gross amount of a emea liability limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isEmeaLiabilityLimitWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the expiry date of a emea liability limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the liability ref of a emea liability limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLiabilityRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


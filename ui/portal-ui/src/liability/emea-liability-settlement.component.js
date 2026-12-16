// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaLiabilitySettlementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Settlement no', 'Liability ref', 'Quantity', 'Rate pct', 'Country code', 'Insured name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.settlementNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.insuredName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the country code of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaLiabilitySettlementWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the currency code of a emea liability settlement for display.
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
 * Formats the currency code of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the rate pct of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRatePct(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the remarks of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the container count of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the country code of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the settlement no of a emea liability settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSettlementNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


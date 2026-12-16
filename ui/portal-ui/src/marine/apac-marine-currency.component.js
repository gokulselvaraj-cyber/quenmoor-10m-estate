// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacMarineCurrencyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Currency no', 'Marine ref', 'Currency code', 'Gross amount', 'Settlement date', 'Sum insured'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.currencyNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.sumInsured ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the settlement date of a apac marine currency for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSettlementDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isApacMarineCurrencyWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacMarineCurrencyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the marine ref of a apac marine currency for display.
 * @param {*} value
 * @returns {string}
 */
export function formatMarineRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the currency no of a apac marine currency for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the gross amount of a apac marine currency for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isApacMarineCurrencyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


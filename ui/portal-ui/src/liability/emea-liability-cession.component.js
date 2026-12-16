// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaLiabilityCessionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Cession no', 'Liability ref', 'Country code', 'Priority', 'Currency code', 'Created by'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.cessionNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.createdBy ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the sum insured of a emea liability cession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSumInsured(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the currency code of a emea liability cession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaLiabilityCessionWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the priority of a emea liability cession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the priority of a emea liability cession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


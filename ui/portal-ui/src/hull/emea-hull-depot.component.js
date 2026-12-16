// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaHullDepotGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Depot no', 'Hull ref', 'Cancelled flag', 'Port of discharge', 'Country code', 'Created ts'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.depotNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.createdTs ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the effective date of a emea hull depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isEmeaHullDepotWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the currency code of a emea hull depot for display.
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
 * Formats the effective date of a emea hull depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the effective date of a emea hull depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the currency code of a emea hull depot for display.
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
 * Formats the depot no of a emea hull depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDepotNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaHullDepotWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


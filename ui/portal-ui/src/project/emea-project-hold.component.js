// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaProjectHoldGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Hold no', 'Project ref', 'Created ts', 'Vessel name', 'Settlement date', 'Expiry date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.holdNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.expiryDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the contact email of a emea project hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the updated ts of a emea project hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the peril code of a emea project hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the hold no of a emea project hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHoldNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaProjectHoldWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectHoldWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the country code of a emea project hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


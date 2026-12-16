// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaReinsuranceBordereauGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Bordereau no', 'Reinsurance ref', 'Rate pct', 'Settlement date', 'Updated ts', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.bordereauNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the remarks of a emea reinsurance bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaReinsuranceBordereauWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the vessel name of a emea reinsurance bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaReinsuranceBordereauWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the reinsurance ref of a emea reinsurance bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReinsuranceRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


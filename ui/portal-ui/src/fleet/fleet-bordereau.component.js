// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class FleetBordereauGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Bordereau no', 'Fleet ref', 'Peril code', 'Contact email', 'Priority', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.bordereauNo ?? ''}</td><td>${r.fleetRef ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the bordereau no of a fleet bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBordereauNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a fleet bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a fleet bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isFleetBordereauWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


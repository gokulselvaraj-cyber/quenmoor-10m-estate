// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class CargoCoverageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Coverage no', 'Cargo ref', 'Contact email', 'Vessel name', 'Container count', 'Lien flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.coverageNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.containerCount ?? ''}</td><td>${r.lienFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isCargoCoverageWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the cargo ref of a cargo coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a cargo coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


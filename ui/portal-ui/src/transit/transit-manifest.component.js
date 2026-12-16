// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class TransitManifestGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Manifest no', 'Transit ref', 'Expiry date', 'Priority', 'Container count', 'Deductible amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.manifestNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.containerCount ?? ''}</td><td>${r.deductibleAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isTransitManifestWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitManifestWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the manifest no of a transit manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatManifestNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


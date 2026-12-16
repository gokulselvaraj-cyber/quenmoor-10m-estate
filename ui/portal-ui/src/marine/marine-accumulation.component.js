// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class MarineAccumulationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Accumulation no', 'Marine ref', 'Settlement date', 'Updated ts', 'Country code', 'Deductible amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.accumulationNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.deductibleAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the marine ref of a marine accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatMarineRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isMarineAccumulationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineAccumulationWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineAccumulationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the vessel name of a marine accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the accumulation no of a marine accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatAccumulationNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isMarineAccumulationWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaProjectAccumulationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Accumulation no', 'Project ref', 'Expiry date', 'Container count', 'Updated ts', 'Gross amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.accumulationNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.containerCount ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.grossAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaProjectAccumulationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the gross amount of a emea project accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the container count of a emea project accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaProjectAccumulationWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the container count of a emea project accumulation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class OffshoreAdjusterGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Adjuster no', 'Offshore ref', 'Approved flag', 'Container count', 'Cargo class', 'Created ts'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.adjusterNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.containerCount ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.createdTs ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the offshore ref of a offshore adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatOffshoreRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a offshore adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isOffshoreAdjusterWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreAdjusterWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the offshore ref of a offshore adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatOffshoreRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


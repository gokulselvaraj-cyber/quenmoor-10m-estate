// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaStorageRouteGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Route no', 'Storage ref', 'Gross weight kg', 'Gross amount', 'Deductible amount', 'Port of loading'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.routeNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.portOfLoading ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the quantity of a emea storage route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageRouteWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the reserve amount of a emea storage route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


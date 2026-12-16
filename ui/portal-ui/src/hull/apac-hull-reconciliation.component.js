// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacHullReconciliationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reconciliation no', 'Hull ref', 'Currency code', 'Cancelled flag', 'Surveyor ref', 'Port of loading'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reconciliationNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.portOfLoading ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacHullReconciliationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the cancelled flag of a apac hull reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancelledFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isApacHullReconciliationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullReconciliationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the quantity of a apac hull reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the reconciliation no of a apac hull reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReconciliationNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of loading of a apac hull reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfLoading(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


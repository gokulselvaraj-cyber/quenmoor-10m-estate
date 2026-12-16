// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaStorageBinderGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Binder no', 'Storage ref', 'Voyage ref', 'Sum insured', 'Treaty ref', 'Approved flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.binderNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.approvedFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the binder no of a emea storage binder for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBinderNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the storage ref of a emea storage binder for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the binder no of a emea storage binder for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBinderNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageBinderWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


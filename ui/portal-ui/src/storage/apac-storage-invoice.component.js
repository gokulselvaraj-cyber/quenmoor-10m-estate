// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacStorageInvoiceGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Invoice no', 'Storage ref', 'Approved flag', 'Status code', 'Cargo class', 'Rate pct'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.invoiceNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.ratePct ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the storage ref of a apac storage invoice for display.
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
 * Formats the storage ref of a apac storage invoice for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a apac storage invoice for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


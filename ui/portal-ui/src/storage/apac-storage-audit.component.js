// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacStorageAuditGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Audit no', 'Storage ref', 'Cancelled flag', 'Gross amount', 'Treaty ref', 'Peril code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.auditNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.perilCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the expiry date of a apac storage audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the peril code of a apac storage audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril code of a apac storage audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


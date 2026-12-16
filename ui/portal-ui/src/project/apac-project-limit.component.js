// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacProjectLimitGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Limit no', 'Project ref', 'Peril code', 'Port of discharge', 'Effective date', 'Status code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.limitNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.effectiveDate ?? ''}</td><td>${r.statusCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the status code of a apac project limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacProjectLimitWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the limit no of a apac project limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLimitNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a apac project limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril code of a apac project limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacTransitCoverageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Coverage no', 'Transit ref', 'Reserve amount', 'Cancelled flag', 'Line count', 'Settlement date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.coverageNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.settlementDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the priority of a apac transit coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a apac transit coverage for display.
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
 * Formats the currency code of a apac transit coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the priority of a apac transit coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the coverage no of a apac transit coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCoverageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


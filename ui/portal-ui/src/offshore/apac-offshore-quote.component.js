// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacOffshoreQuoteGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Quote no', 'Offshore ref', 'Cancelled flag', 'Settlement date', 'Created ts', 'Effective date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.quoteNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.effectiveDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the insured name of a apac offshore quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a apac offshore quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quote no of a apac offshore quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuoteNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


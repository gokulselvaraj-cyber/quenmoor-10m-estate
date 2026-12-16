// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class InlandQuoteGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Quote no', 'Inland ref', 'Deductible amount', 'Rate pct', 'Treaty ref', 'Surveyor ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.quoteNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.surveyorRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the deductible amount of a inland quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the inland ref of a inland quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInlandRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a inland quote for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class InlandCancellationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Cancellation no', 'Inland ref', 'Created ts', 'Insured name', 'Line count', 'Rate pct'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.cancellationNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.ratePct ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the cancellation no of a inland cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancellationNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a inland cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


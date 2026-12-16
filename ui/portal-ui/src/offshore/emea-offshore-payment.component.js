// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaOffshorePaymentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Payment no', 'Offshore ref', 'Line count', 'Updated ts', 'Port of loading', 'Priority'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.paymentNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.priority ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the line count of a emea offshore payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the priority of a emea offshore payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


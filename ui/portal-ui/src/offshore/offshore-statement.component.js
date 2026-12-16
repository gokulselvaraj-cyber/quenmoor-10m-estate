// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class OffshoreStatementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Statement no', 'Offshore ref', 'Updated ts', 'Remarks', 'Created ts', 'Priority'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.statementNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.priority ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the offshore ref of a offshore statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatOffshoreRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isOffshoreStatementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


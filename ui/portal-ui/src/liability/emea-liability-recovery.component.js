// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaLiabilityRecoveryGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Recovery no', 'Liability ref', 'Priority', 'Status code', 'Voyage ref', 'Cancelled flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.recoveryNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the recovery no of a emea liability recovery for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRecoveryNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril code of a emea liability recovery for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


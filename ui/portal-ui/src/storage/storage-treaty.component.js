// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageTreatyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Treaty no', 'Storage ref', 'Insured name', 'Priority', 'Approved flag', 'Treaty ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.treatyNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.treatyRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the treaty no of a storage treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a storage treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


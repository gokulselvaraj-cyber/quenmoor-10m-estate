// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaMarineRetrocessionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Retrocession no', 'Marine ref', 'Created ts', 'Settlement date', 'Treaty ref', 'Contact email'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.retrocessionNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.contactEmail ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the created ts of a emea marine retrocession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the created ts of a emea marine retrocession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isEmeaMarineRetrocessionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the settlement date of a emea marine retrocession for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSettlementDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}


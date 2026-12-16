// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaTransitReserveGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reserve no', 'Transit ref', 'Voyage ref', 'Rate pct', 'Peril code', 'Status code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reserveNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.statusCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaTransitReserveWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the voyage ref of a emea transit reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created ts of a emea transit reserve for display.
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
 * Formats the remarks of a emea transit reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the reserve no of a emea transit reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaTransitReserveWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


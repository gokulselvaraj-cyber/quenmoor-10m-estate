// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaStorageSalvageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Salvage no', 'Storage ref', 'Updated ts', 'Treaty ref', 'Reserve amount', 'Sum insured'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.salvageNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.sumInsured ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the tax amount of a emea storage salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the salvage no of a emea storage salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSalvageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageSalvageWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the storage ref of a emea storage salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageSalvageWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the created ts of a emea storage salvage for display.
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
 * Formats the salvage no of a emea storage salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSalvageNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


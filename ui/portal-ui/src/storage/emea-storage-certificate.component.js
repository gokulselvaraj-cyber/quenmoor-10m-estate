// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaStorageCertificateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Certificate no', 'Storage ref', 'Reserve amount', 'Rate pct', 'Approved flag', 'Quantity'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.certificateNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.quantity ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the gross weight kg of a emea storage certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the storage ref of a emea storage certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageCertificateWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the rate pct of a emea storage certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRatePct(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the certificate no of a emea storage certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaStorageCertificateWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the storage ref of a emea storage certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


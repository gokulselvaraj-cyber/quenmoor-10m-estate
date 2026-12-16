// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class MarineCertificateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Certificate no', 'Marine ref', 'Remarks', 'Expiry date', 'Gross weight kg', 'Lien flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.certificateNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.lienFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isMarineCertificateWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the settlement date of a marine certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSettlementDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isMarineCertificateWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the expiry date of a marine certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the tax amount of a marine certificate for display.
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
 * Formats the certificate no of a marine certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the certificate no of a marine certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


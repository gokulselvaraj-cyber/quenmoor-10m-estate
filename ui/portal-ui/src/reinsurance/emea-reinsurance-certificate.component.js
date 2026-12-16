// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaReinsuranceCertificateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Certificate no', 'Reinsurance ref', 'Country code', 'Currency code', 'Sum insured', 'Updated ts'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.certificateNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.updatedTs ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaReinsuranceCertificateWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaReinsuranceCertificateWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the currency code of a emea reinsurance certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the certificate no of a emea reinsurance certificate for display.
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
 * Formats the certificate no of a emea reinsurance certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a emea reinsurance certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaReinsuranceCertificateWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the port of discharge of a emea reinsurance certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a emea reinsurance certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


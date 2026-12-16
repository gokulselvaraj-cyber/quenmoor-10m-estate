// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacReinsuranceWarrantyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Warranty no', 'Reinsurance ref', 'Gross amount', 'Tax amount', 'Port of discharge', 'Effective date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.warrantyNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.effectiveDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the effective date of a apac reinsurance warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isApacReinsuranceWarrantyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the warranty no of a apac reinsurance warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatWarrantyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a apac reinsurance warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacReinsuranceWarrantyWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the gross amount of a apac reinsurance warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the reinsurance ref of a apac reinsurance warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReinsuranceRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


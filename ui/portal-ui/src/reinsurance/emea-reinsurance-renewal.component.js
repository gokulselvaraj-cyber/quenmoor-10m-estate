// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaReinsuranceRenewalGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Renewal no', 'Reinsurance ref', 'Gross amount', 'Gross weight kg', 'Approved flag', 'Insured name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.renewalNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.insuredName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the gross amount of a emea reinsurance renewal for display.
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
 * Formats the gross weight kg of a emea reinsurance renewal for display.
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
 * Formats the renewal no of a emea reinsurance renewal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRenewalNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a emea reinsurance renewal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the gross amount of a emea reinsurance renewal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the insured name of a emea reinsurance renewal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the gross weight kg of a emea reinsurance renewal for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isEmeaReinsuranceRenewalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


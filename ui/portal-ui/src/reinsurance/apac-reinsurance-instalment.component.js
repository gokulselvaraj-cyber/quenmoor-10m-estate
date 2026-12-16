// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacReinsuranceInstalmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Instalment no', 'Reinsurance ref', 'Cargo class', 'Approved flag', 'Tax amount', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.instalmentNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the tax amount of a apac reinsurance instalment for display.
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
 * Formats the tax amount of a apac reinsurance instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the tax amount of a apac reinsurance instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the updated ts of a apac reinsurance instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the gross weight kg of a apac reinsurance instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


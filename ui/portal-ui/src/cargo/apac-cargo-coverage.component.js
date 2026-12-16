// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacCargoCoverageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Coverage no', 'Cargo ref', 'Expiry date', 'Effective date', 'Surveyor ref', 'Approved flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.coverageNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.effectiveDate ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.approvedFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the coverage no of a apac cargo coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCoverageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the reserve amount of a apac cargo coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the approved flag of a apac cargo coverage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatApprovedFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}


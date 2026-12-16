// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacHullCertificateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Certificate no', 'Hull ref', 'Quantity', 'Effective date', 'Approved flag', 'Cancelled flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.certificateNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.effectiveDate ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.cancelledFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacHullCertificateWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the surveyor ref of a apac hull certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacHullCertificateWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


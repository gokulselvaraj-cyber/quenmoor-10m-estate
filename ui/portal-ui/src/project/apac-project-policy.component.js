// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacProjectPolicyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Policy no', 'Project ref', 'Contact email', 'Net amount', 'Insured name', 'Sum insured'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.policyNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.netAmount ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.sumInsured ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the insured name of a apac project policy for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacProjectPolicyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacProjectPolicyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


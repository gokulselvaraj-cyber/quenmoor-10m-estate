// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaBrokerPolicyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Policy no', 'Broker ref', 'Gross amount', 'Tax amount', 'Treaty ref', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.policyNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaBrokerPolicyWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the gross amount of a emea broker policy for display.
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
 * Formats the policy no of a emea broker policy for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPolicyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the broker ref of a emea broker policy for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


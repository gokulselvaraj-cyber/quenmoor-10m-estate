// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ReinsurancePortGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Port no', 'Reinsurance ref', 'Status code', 'Reserve amount', 'Sum insured', 'Broker ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.portNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.brokerRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the reinsurance ref of a reinsurance port for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReinsuranceRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port no of a reinsurance port for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isReinsurancePortWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsurancePortWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the port of loading of a reinsurance port for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfLoading(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


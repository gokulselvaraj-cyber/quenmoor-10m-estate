// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerHoldGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Hold no', 'Broker ref', 'Tax amount', 'Voyage ref', 'Gross amount', 'Country code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.holdNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.countryCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the cargo class of a broker hold for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoClass(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isBrokerHoldWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


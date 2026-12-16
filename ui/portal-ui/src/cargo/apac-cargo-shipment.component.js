// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacCargoShipmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Shipment no', 'Cargo ref', 'Settlement date', 'Currency code', 'Port of discharge', 'Insured name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.shipmentNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.insuredName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacCargoShipmentWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoShipmentWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the shipment no of a apac cargo shipment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatShipmentNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


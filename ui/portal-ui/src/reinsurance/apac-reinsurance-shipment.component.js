// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacReinsuranceShipmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Shipment no', 'Reinsurance ref', 'Gross amount', 'Created by', 'Treaty ref', 'Surveyor ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.shipmentNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.createdBy ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.surveyorRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacReinsuranceShipmentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the treaty ref of a apac reinsurance shipment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the remarks of a apac reinsurance shipment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


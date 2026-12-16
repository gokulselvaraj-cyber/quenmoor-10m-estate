// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaBrokerShipmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Shipment no', 'Broker ref', 'Expiry date', 'Created ts', 'Insured name', 'Line count'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.shipmentNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.lineCount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the created ts of a emea broker shipment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the insured name of a emea broker shipment for display.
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
 * Formats the lien flag of a emea broker shipment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}


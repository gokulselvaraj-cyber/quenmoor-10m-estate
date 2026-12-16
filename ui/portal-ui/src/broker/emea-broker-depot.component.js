// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaBrokerDepotGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Depot no', 'Broker ref', 'Insured name', 'Port of discharge', 'Country code', 'Gross amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.depotNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.grossAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the port of loading of a emea broker depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfLoading(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the broker ref of a emea broker depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


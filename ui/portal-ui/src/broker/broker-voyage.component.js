// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerVoyageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Voyage no', 'Broker ref', 'Cancelled flag', 'Settlement date', 'Gross amount', 'Surveyor ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.voyageNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.surveyorRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the remarks of a broker voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the voyage no of a broker voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


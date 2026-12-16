// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerIncidentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Incident no', 'Broker ref', 'Created ts', 'Expiry date', 'Effective date', 'Currency code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.incidentNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.effectiveDate ?? ''}</td><td>${r.currencyCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the deductible amount of a broker incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the broker ref of a broker incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


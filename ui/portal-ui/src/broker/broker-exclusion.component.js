// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerExclusionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Exclusion no', 'Broker ref', 'Contact email', 'Currency code', 'Updated ts', 'Peril code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.exclusionNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.perilCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the gross amount of a broker exclusion for display.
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
 * Formats the remarks of a broker exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


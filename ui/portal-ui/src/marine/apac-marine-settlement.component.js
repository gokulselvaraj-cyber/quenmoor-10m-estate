// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacMarineSettlementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Settlement no', 'Marine ref', 'Broker ref', 'Quantity', 'Sum insured', 'Status code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.settlementNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.statusCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the port of loading of a apac marine settlement for display.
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
 * Formats the rate pct of a apac marine settlement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRatePct(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


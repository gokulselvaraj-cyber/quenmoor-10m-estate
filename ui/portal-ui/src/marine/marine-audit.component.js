// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class MarineAuditGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Audit no', 'Marine ref', 'Vessel name', 'Port of loading', 'Broker ref', 'Tax amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.auditNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.taxAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the vessel name of a marine audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the expiry date of a marine audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}


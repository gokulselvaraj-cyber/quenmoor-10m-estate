// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaTransitReconciliationGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reconciliation no', 'Transit ref', 'Sum insured', 'Cargo class', 'Broker ref', 'Vessel name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reconciliationNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.vesselName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the transit ref of a emea transit reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTransitRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the vessel name of a emea transit reconciliation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


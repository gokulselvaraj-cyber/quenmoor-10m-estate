// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ReinsuranceVesselGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Vessel no', 'Reinsurance ref', 'Updated ts', 'Gross amount', 'Country code', 'Broker ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.vesselNo ?? ''}</td><td>${r.reinsuranceRef ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.brokerRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the reinsurance ref of a reinsurance vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReinsuranceRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the sum insured of a reinsurance vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSumInsured(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


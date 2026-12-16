// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacFleetVoyageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Voyage no', 'Fleet ref', 'Vessel name', 'Sum insured', 'Port of discharge', 'Peril code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.voyageNo ?? ''}</td><td>${r.fleetRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.perilCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the status code of a apac fleet voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the sum insured of a apac fleet voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSumInsured(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


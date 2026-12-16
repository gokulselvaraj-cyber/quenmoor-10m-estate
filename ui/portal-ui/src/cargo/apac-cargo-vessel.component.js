// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacCargoVesselGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Vessel no', 'Cargo ref', 'Tax amount', 'Gross weight kg', 'Deductible amount', 'Cancelled flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.vesselNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.cancelledFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the deductible amount of a apac cargo vessel for display.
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
 * Formats the status code of a apac cargo vessel for display.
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
 * Formats the cancelled flag of a apac cargo vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancelledFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the deductible amount of a apac cargo vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleAmount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


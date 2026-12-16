// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaCargoWarrantyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Warranty no', 'Cargo ref', 'Remarks', 'Reserve amount', 'Quantity', 'Port of discharge'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.warrantyNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.portOfDischarge ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the cancelled flag of a emea cargo warranty for display.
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
 * Formats the warranty no of a emea cargo warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatWarrantyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the warranty no of a emea cargo warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatWarrantyNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


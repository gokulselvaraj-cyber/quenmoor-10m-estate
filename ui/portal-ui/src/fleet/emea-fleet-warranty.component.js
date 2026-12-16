// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaFleetWarrantyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Warranty no', 'Fleet ref', 'Gross weight kg', 'Remarks', 'Container count', 'Currency code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.warrantyNo ?? ''}</td><td>${r.fleetRef ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.containerCount ?? ''}</td><td>${r.currencyCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the fleet ref of a emea fleet warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatFleetRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the warranty no of a emea fleet warranty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatWarrantyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


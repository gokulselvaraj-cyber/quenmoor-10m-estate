// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerReserveGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Reserve no', 'Broker ref', 'Gross weight kg', 'Voyage ref', 'Peril code', 'Tax amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.reserveNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.grossWeightKg ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.taxAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isBrokerReserveWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the reserve no of a broker reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isBrokerReserveWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the reserve no of a broker reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a broker reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the tax amount of a broker reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the treaty ref of a broker reserve for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


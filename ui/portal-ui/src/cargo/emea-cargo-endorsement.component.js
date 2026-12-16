// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaCargoEndorsementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Endorsement no', 'Cargo ref', 'Currency code', 'Contact email', 'Expiry date', 'Broker ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.endorsementNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.brokerRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaCargoEndorsementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the insured name of a emea cargo endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the reserve amount of a emea cargo endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


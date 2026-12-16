// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaHullCertificateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Certificate no', 'Hull ref', 'Deductible amount', 'Surveyor ref', 'Broker ref', 'Reserve amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.certificateNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the country code of a emea hull certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaHullCertificateWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the country code of a emea hull certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacTransitPaymentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Payment no', 'Transit ref', 'Expiry date', 'Approved flag', 'Treaty ref', 'Currency code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.paymentNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.expiryDate ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.currencyCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the treaty ref of a apac transit payment for display.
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
 * Formats the transit ref of a apac transit payment for display.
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
 * Formats the transit ref of a apac transit payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTransitRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a apac transit payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the expiry date of a apac transit payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the transit ref of a apac transit payment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTransitRef3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


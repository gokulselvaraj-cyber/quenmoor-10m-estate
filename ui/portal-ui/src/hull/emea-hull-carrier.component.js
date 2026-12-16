// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaHullCarrierGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Carrier no', 'Hull ref', 'Contact email', 'Status code', 'Cancelled flag', 'Container count'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.carrierNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.containerCount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the remarks of a emea hull carrier for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the remarks of a emea hull carrier for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaHullCarrierWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullCarrierWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the carrier no of a emea hull carrier for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCarrierNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the carrier no of a emea hull carrier for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCarrierNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaHullCarrierWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


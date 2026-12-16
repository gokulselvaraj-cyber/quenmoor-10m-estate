// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class TransitStatementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Statement no', 'Transit ref', 'Port of discharge', 'Country code', 'Broker ref', 'Cancelled flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.statementNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the vessel name of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isTransitStatementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the peril code of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the vessel name of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isTransitStatementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the statement no of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the vessel name of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isTransitStatementWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the broker ref of a transit statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isTransitStatementWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


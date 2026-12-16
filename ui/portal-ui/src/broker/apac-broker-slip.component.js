// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacBrokerSlipGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Slip no', 'Broker ref', 'Priority', 'Vessel name', 'Reserve amount', 'Currency code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.slipNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.currencyCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacBrokerSlipWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the priority of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacBrokerSlipWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerSlipWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the reserve amount of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the lien flag of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isApacBrokerSlipWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the slip no of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSlipNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the broker ref of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacBrokerSlipWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


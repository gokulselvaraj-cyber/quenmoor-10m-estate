// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerAdjusterGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Adjuster no', 'Broker ref', 'Created ts', 'Status code', 'Lien flag', 'Gross amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.adjusterNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.grossAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the status code of a broker adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isBrokerAdjusterWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerAdjusterWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerAdjusterWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the surveyor ref of a broker adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created ts of a broker adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isBrokerAdjusterWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the created ts of a broker adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the adjuster no of a broker adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatAdjusterNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


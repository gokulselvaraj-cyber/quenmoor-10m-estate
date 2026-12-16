// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class LiabilityIncidentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Incident no', 'Liability ref', 'Broker ref', 'Cargo class', 'Treaty ref', 'Settlement date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.incidentNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.settlementDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the priority of a liability incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isLiabilityIncidentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the treaty ref of a liability incident for display.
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
 * Formats the liability ref of a liability incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLiabilityRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


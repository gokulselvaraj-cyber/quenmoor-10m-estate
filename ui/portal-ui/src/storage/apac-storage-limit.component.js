// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacStorageLimitGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Limit no', 'Storage ref', 'Tax amount', 'Voyage ref', 'Sum insured', 'Broker ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.limitNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.brokerRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the tax amount of a apac storage limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isApacStorageLimitWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the voyage ref of a apac storage limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacStorageLimitWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


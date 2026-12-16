// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacInlandVesselGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Vessel no', 'Inland ref', 'Line count', 'Lien flag', 'Peril code', 'Rate pct'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.vesselNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.ratePct ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacInlandVesselWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the gross amount of a apac inland vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the line count of a apac inland vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the line count of a apac inland vessel for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


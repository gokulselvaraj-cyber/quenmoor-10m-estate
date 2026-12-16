// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class HullRateGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Rate no', 'Hull ref', 'Treaty ref', 'Country code', 'Updated ts', 'Effective date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.rateNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.effectiveDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the hull ref of a hull rate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHullRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a hull rate for display.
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
 * Formats the hull ref of a hull rate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHullRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of loading of a hull rate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfLoading(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


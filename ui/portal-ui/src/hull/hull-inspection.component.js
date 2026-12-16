// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class HullInspectionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Inspection no', 'Hull ref', 'Priority', 'Created ts', 'Approved flag', 'Deductible amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.inspectionNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.deductibleAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the priority of a hull inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isHullInspectionWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the remarks of a hull inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class InlandBinderGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Binder no', 'Inland ref', 'Vessel name', 'Priority', 'Peril code', 'Approved flag'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.binderNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.approvedFlag ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isInlandBinderWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the surveyor ref of a inland binder for display.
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
 * Formats the net amount of a inland binder for display.
 * @param {*} value
 * @returns {string}
 */
export function formatNetAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


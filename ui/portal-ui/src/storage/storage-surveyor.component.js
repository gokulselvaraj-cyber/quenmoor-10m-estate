// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageSurveyorGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Surveyor no', 'Storage ref', 'Net amount', 'Approved flag', 'Reserve amount', 'Container count'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.surveyorNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.netAmount ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.containerCount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isStorageSurveyorWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageSurveyorWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the net amount of a storage surveyor for display.
 * @param {*} value
 * @returns {string}
 */
export function formatNetAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


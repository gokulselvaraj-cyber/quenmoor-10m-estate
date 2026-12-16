// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacStorageClauseGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Clause no', 'Storage ref', 'Port of discharge', 'Line count', 'Insured name', 'Voyage ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.clauseNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.voyageRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacStorageClauseWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the container count of a apac storage clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the clause no of a apac storage clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatClauseNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacStorageClauseWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the container count of a apac storage clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a apac storage clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


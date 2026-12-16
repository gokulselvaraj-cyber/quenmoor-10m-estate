// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacCargoTreatyGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Treaty no', 'Cargo ref', 'Priority', 'Gross amount', 'Status code', 'Remarks'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.treatyNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.priority ?? ''}</td><td>${r.grossAmount ?? ''}</td><td>${r.statusCode ?? ''}</td><td>${r.remarks ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the treaty no of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty no of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the voyage ref of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacCargoTreatyWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the priority of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacCargoTreatyWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the treaty no of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyNo3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the cargo ref of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty no of a apac cargo treaty for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyNo4(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


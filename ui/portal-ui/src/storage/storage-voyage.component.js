// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageVoyageGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Voyage no', 'Storage ref', 'Approved flag', 'Deductible amount', 'Insured name', 'Voyage ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.voyageNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.approvedFlag ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.voyageRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the storage ref of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the lien flag of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the lien flag of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isStorageVoyageWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the storage ref of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the storage ref of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the storage ref of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStorageRef4(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the line count of a storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageEndorsementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Endorsement no', 'Storage ref', 'Lien flag', 'Currency code', 'Reserve amount', 'Vessel name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.endorsementNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.vesselName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the endorsement no of a storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEndorsementNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the lien flag of a storage endorsement for display.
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
 * Formats the endorsement no of a storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEndorsementNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the approved flag of a storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatApprovedFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isStorageEndorsementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


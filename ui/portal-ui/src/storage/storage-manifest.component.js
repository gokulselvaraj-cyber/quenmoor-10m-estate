// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageManifestGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Manifest no', 'Storage ref', 'Cargo class', 'Surveyor ref', 'Remarks', 'Net amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.manifestNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.netAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the remarks of a storage manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isStorageManifestWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the country code of a storage manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the country code of a storage manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


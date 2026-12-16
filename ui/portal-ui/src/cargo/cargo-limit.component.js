// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class CargoLimitGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Limit no', 'Cargo ref', 'Country code', 'Insured name', 'Line count', 'Tax amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.limitNo ?? ''}</td><td>${r.cargoRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.taxAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the contact email of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the country code of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isCargoLimitWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the cancelled flag of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancelledFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the status code of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the status code of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatusCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a cargo limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


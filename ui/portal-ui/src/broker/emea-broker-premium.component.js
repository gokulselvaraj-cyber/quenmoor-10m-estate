// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaBrokerPremiumGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Premium no', 'Broker ref', 'Line count', 'Tax amount', 'Treaty ref', 'Port of loading'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.premiumNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.lineCount ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.portOfLoading ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaBrokerPremiumWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the tax amount of a emea broker premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the premium no of a emea broker premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPremiumNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the lien flag of a emea broker premium for display.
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
 * Formats the treaty ref of a emea broker premium for display.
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
 * Formats the line count of a emea broker premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a emea broker premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the line count of a emea broker premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


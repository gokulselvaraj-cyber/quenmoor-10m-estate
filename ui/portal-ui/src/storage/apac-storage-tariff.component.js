// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacStorageTariffGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Tariff no', 'Storage ref', 'Country code', 'Cancelled flag', 'Voyage ref', 'Status code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.tariffNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.statusCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isApacStorageTariffWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the tariff no of a apac storage tariff for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTariffNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the country code of a apac storage tariff for display.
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
 * Formats the cancelled flag of a apac storage tariff for display.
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
 * Formats the tax amount of a apac storage tariff for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


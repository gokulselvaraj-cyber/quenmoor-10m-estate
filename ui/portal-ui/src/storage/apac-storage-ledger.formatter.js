// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the ledger no of a apac storage ledger for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLedgerNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the gross weight kg of a apac storage ledger for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the ledger no of a apac storage ledger for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLedgerNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


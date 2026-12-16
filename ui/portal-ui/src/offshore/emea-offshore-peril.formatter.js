// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function isEmeaOffshorePerilWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the settlement date of a emea offshore peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSettlementDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the peril no of a emea offshore peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


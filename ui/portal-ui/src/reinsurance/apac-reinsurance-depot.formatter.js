// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the country code of a apac reinsurance depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacReinsuranceDepotWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the country code of a apac reinsurance depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacReinsuranceDepotWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the country code of a apac reinsurance depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


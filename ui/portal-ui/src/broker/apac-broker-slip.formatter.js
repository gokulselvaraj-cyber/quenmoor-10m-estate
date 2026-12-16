// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the priority of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the currency code of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the priority of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPriority2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacBrokerSlipWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the currency code of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the vessel name of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the currency code of a apac broker slip for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCurrencyCode3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


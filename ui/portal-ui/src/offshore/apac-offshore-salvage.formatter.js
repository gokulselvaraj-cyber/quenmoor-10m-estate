// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the contact email of a apac offshore salvage for display.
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
 * Formats the offshore ref of a apac offshore salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatOffshoreRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacOffshoreSalvageWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the salvage no of a apac offshore salvage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSalvageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


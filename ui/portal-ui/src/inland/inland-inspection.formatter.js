// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function isInlandInspectionWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandInspectionWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the inspection no of a inland inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInspectionNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the inspection no of a inland inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInspectionNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


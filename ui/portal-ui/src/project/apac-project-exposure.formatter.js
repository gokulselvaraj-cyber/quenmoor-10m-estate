// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the exposure no of a apac project exposure for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExposureNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the project ref of a apac project exposure for display.
 * @param {*} value
 * @returns {string}
 */
export function formatProjectRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a apac project exposure for display.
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
 * Formats the effective date of a apac project exposure for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}


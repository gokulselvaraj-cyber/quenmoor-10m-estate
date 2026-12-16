// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the cancelled flag of a broker statement for display.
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
 * Formats the broker ref of a broker statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the statement no of a broker statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the statement no of a broker statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


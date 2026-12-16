// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the lien flag of a emea hull clause for display.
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
 * Formats the clause no of a emea hull clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatClauseNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaHullClauseWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullClauseWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the clause no of a emea hull clause for display.
 * @param {*} value
 * @returns {string}
 */
export function formatClauseNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


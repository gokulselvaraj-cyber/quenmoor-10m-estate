// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function isEmeaStorageEndorsementWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the voyage ref of a emea storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a emea storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a emea storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a emea storage endorsement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the rate pct of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRatePct(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the updated ts of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the voyage no of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the rate pct of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRatePct2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isEmeaStorageVoyageWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the updated ts of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isEmeaStorageVoyageWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the container count of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the voyage no of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the voyage ref of a emea storage voyage for display.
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
 * Formats the container count of a emea storage voyage for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


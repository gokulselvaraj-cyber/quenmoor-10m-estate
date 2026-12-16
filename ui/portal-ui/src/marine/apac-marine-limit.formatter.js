// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the expiry date of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isApacMarineLimitWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the limit no of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLimitNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created by of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedBy(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created ts of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the lien flag of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isApacMarineLimitWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacMarineLimitWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the limit no of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLimitNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the marine ref of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatMarineRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the tax amount of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the tax amount of a apac marine limit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


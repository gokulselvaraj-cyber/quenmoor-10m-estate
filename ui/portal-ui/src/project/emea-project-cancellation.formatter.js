// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the net amount of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatNetAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the country code of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the cargo class of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoClass(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the net amount of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatNetAmount2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the port of discharge of a emea project cancellation for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaProjectCancellationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectCancellationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


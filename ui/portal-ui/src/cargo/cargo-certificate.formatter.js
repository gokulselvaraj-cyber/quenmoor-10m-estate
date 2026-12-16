// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the certificate no of a cargo certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isCargoCertificateWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoCertificateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the updated ts of a cargo certificate for display.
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
 * Formats the port of discharge of a cargo certificate for display.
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
 * Formats the line count of a cargo certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLineCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the certificate no of a cargo certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCertificateNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the updated ts of a cargo certificate for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}


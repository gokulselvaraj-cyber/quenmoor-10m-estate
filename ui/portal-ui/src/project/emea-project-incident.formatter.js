// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function isEmeaProjectIncidentWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the incident no of a emea project incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatIncidentNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created ts of a emea project incident for display.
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
 * Formats the line count of a emea project incident for display.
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
 * Formats the gross weight kg of a emea project incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatGrossWeightKg(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the project ref of a emea project incident for display.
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
 * Formats the project ref of a emea project incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatProjectRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the incident no of a emea project incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatIncidentNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaProjectIncidentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the incident no of a emea project incident for display.
 * @param {*} value
 * @returns {string}
 */
export function formatIncidentNo3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


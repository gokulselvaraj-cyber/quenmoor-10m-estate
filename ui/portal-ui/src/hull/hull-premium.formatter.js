// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the hull ref of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHullRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the hull ref of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHullRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isHullPremiumWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the premium no of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPremiumNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the effective date of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the sum insured of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSumInsured(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the surveyor ref of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isHullPremiumWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the remarks of a hull premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


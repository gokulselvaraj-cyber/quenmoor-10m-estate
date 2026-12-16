// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the insured no of a hull insured for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the hull ref of a hull insured for display.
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
 * Formats the hull ref of a hull insured for display.
 * @param {*} value
 * @returns {string}
 */
export function formatHullRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the expiry date of a hull insured for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExpiryDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

export function isHullInsuredWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the insured no of a hull insured for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isHullInsuredWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the insured no of a hull insured for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredNo3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


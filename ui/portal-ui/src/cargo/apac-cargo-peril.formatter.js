// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function isApacCargoPerilWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the cargo ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created by of a apac cargo peril for display.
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
 * Formats the treaty ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacCargoPerilWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the treaty ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef4(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril no of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isApacCargoPerilWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the voyage ref of a apac cargo peril for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVoyageRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


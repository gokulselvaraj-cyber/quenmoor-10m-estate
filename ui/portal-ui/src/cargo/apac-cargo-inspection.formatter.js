// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the cancelled flag of a apac cargo inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCancelledFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

/**
 * Formats the remarks of a apac cargo inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRemarks(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the surveyor ref of a apac cargo inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the reserve amount of a apac cargo inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the inspection no of a apac cargo inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInspectionNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


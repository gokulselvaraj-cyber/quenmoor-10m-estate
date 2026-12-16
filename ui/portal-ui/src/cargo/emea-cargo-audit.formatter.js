// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

/**
 * Formats the surveyor ref of a emea cargo audit for display.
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
 * Formats the audit no of a emea cargo audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatAuditNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the audit no of a emea cargo audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatAuditNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the surveyor ref of a emea cargo audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the lien flag of a emea cargo audit for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}


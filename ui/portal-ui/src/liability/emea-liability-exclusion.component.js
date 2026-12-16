// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaLiabilityExclusionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Exclusion no', 'Liability ref', 'Reserve amount', 'Cargo class', 'Remarks', 'Surveyor ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.exclusionNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.cargoClass ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.surveyorRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the exclusion no of a emea liability exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExclusionNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created ts of a emea liability exclusion for display.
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
 * Formats the port of discharge of a emea liability exclusion for display.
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
 * Formats the exclusion no of a emea liability exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExclusionNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the exclusion no of a emea liability exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatExclusionNo3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the surveyor ref of a emea liability exclusion for display.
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
 * Formats the surveyor ref of a emea liability exclusion for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


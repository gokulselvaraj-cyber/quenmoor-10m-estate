// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class HullStatementGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Statement no', 'Hull ref', 'Rate pct', 'Created by', 'Port of discharge', 'Treaty ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.statementNo ?? ''}</td><td>${r.hullRef ?? ''}</td><td>${r.ratePct ?? ''}</td><td>${r.createdBy ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.treatyRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the statement no of a hull statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the statement no of a hull statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the statement no of a hull statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the statement no of a hull statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatStatementNo4(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the vessel name of a hull statement for display.
 * @param {*} value
 * @returns {string}
 */
export function formatVesselName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaInlandInstalmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Instalment no', 'Inland ref', 'Port of loading', 'Voyage ref', 'Vessel name', 'Peril code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.instalmentNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.perilCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the peril code of a emea inland instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril code of a emea inland instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the inland ref of a emea inland instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInlandRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the peril code of a emea inland instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPerilCode3(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the instalment no of a emea inland instalment for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInstalmentNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaOffshoreInspectionGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Inspection no', 'Offshore ref', 'Peril code', 'Sum insured', 'Deductible amount', 'Gross weight kg'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.inspectionNo ?? ''}</td><td>${r.offshoreRef ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.sumInsured ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.grossWeightKg ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the peril code of a emea offshore inspection for display.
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
 * Formats the broker ref of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isEmeaOffshoreInspectionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

/**
 * Formats the inspection no of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInspectionNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the container count of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the tax amount of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTaxAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

/**
 * Formats the inspection no of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInspectionNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the offshore ref of a emea offshore inspection for display.
 * @param {*} value
 * @returns {string}
 */
export function formatOffshoreRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


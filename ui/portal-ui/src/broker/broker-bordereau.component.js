// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class BrokerBordereauGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Bordereau no', 'Broker ref', 'Reserve amount', 'Surveyor ref', 'Deductible amount', 'Effective date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.bordereauNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.deductibleAmount ?? ''}</td><td>${r.effectiveDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the bordereau no of a broker bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBordereauNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the insured name of a broker bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatInsuredName(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the broker ref of a broker bordereau for display.
 * @param {*} value
 * @returns {string}
 */
export function formatBrokerRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


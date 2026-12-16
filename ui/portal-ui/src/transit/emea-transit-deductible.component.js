// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaTransitDeductibleGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Deductible no', 'Transit ref', 'Broker ref', 'Vessel name', 'Cancelled flag', 'Voyage ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.deductibleNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.vesselName ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.voyageRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isEmeaTransitDeductibleWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitDeductibleWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

/**
 * Formats the deductible no of a emea transit deductible for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the deductible no of a emea transit deductible for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleNo2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


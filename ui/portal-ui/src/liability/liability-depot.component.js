// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class LiabilityDepotGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Depot no', 'Liability ref', 'Contact email', 'Currency code', 'Port of loading', 'Peril code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.depotNo ?? ''}</td><td>${r.liabilityRef ?? ''}</td><td>${r.contactEmail ?? ''}</td><td>${r.currencyCode ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.perilCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the effective date of a liability depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatEffectiveDate(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the depot no of a liability depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDepotNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the updated ts of a liability depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatUpdatedTs(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Date(value).toLocaleDateString('en-GB', { day: '2-digit', month: 'short', year: 'numeric' });
}

/**
 * Formats the liability ref of a liability depot for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLiabilityRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


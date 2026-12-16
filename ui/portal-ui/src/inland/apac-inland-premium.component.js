// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacInlandPremiumGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Premium no', 'Inland ref', 'Reserve amount', 'Created ts', 'Country code', 'Created by'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.premiumNo ?? ''}</td><td>${r.inlandRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.createdTs ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.createdBy ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the inland ref of a apac inland premium for display.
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
 * Formats the reserve amount of a apac inland premium for display.
 * @param {*} value
 * @returns {string}
 */
export function formatReserveAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}


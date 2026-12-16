// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacBrokerRouteGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Route no', 'Broker ref', 'Settlement date', 'Tax amount', 'Lien flag', 'Contact email'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.routeNo ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.settlementDate ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.lienFlag ?? ''}</td><td>${r.contactEmail ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the contact email of a apac broker route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the treaty ref of a apac broker route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatTreatyRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the contact email of a apac broker route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContactEmail2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the route no of a apac broker route for display.
 * @param {*} value
 * @returns {string}
 */
export function formatRouteNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


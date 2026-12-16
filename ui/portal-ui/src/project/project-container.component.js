// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ProjectContainerGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Container no', 'Project ref', 'Quantity', 'Reserve amount', 'Peril code', 'Effective date'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.containerNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.quantity ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.perilCode ?? ''}</td><td>${r.effectiveDate ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the quantity of a project container for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the container no of a project container for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the quantity of a project container for display.
 * @param {*} value
 * @returns {string}
 */
export function formatQuantity2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the created by of a project container for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCreatedBy(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


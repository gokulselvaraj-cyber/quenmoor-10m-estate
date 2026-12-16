// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class StorageTariffGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Tariff no', 'Storage ref', 'Voyage ref', 'Remarks', 'Port of discharge', 'Surveyor ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.tariffNo ?? ''}</td><td>${r.storageRef ?? ''}</td><td>${r.voyageRef ?? ''}</td><td>${r.remarks ?? ''}</td><td>${r.portOfDischarge ?? ''}</td><td>${r.surveyorRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the lien flag of a storage tariff for display.
 * @param {*} value
 * @returns {string}
 */
export function formatLienFlag(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return value ? 'Yes' : 'No';
}

export function isStorageTariffWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


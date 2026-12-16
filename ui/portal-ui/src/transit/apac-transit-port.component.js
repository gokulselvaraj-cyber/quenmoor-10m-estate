// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ApacTransitPortGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Port no', 'Transit ref', 'Net amount', 'Surveyor ref', 'Treaty ref', 'Reserve amount'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.portNo ?? ''}</td><td>${r.transitRef ?? ''}</td><td>${r.netAmount ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.reserveAmount ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the deductible amount of a apac transit port for display.
 * @param {*} value
 * @returns {string}
 */
export function formatDeductibleAmount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return new Intl.NumberFormat('en-GB', { style: 'decimal', minimumFractionDigits: 2 }).format(Number(value));
}

export function isApacTransitPortWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


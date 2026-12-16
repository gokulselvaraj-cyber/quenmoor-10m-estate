// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class MarineExposureGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Exposure no', 'Marine ref', 'Port of loading', 'Treaty ref', 'Surveyor ref', 'Currency code'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.exposureNo ?? ''}</td><td>${r.marineRef ?? ''}</td><td>${r.portOfLoading ?? ''}</td><td>${r.treatyRef ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.currencyCode ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the cargo class of a marine exposure for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCargoClass(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the container count of a marine exposure for display.
 * @param {*} value
 * @returns {string}
 */
export function formatContainerCount(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


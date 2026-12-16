// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class EmeaFleetAdjusterGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Adjuster no', 'Fleet ref', 'Broker ref', 'Surveyor ref', 'Country code', 'Port of discharge'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.adjusterNo ?? ''}</td><td>${r.fleetRef ?? ''}</td><td>${r.brokerRef ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.countryCode ?? ''}</td><td>${r.portOfDischarge ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the country code of a emea fleet adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatCountryCode(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the port of discharge of a emea fleet adjuster for display.
 * @param {*} value
 * @returns {string}
 */
export function formatPortOfDischarge(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


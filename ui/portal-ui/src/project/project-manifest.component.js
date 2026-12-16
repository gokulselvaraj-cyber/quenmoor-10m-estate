// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class ProjectManifestGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Manifest no', 'Project ref', 'Insured name', 'Surveyor ref', 'Tax amount', 'Voyage ref'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.manifestNo ?? ''}</td><td>${r.projectRef ?? ''}</td><td>${r.insuredName ?? ''}</td><td>${r.surveyorRef ?? ''}</td><td>${r.taxAmount ?? ''}</td><td>${r.voyageRef ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

/**
 * Formats the surveyor ref of a project manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

export function isProjectManifestWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

/**
 * Formats the manifest no of a project manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatManifestNo(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}

/**
 * Formats the surveyor ref of a project manifest for display.
 * @param {*} value
 * @returns {string}
 */
export function formatSurveyorRef2(value) {
  if (value === null || value === undefined || value === '') {
    return '-';
  }
  return String(value).trim();
}


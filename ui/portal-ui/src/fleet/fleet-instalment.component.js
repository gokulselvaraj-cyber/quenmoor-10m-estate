// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export class FleetInstalmentGrid {
  constructor(root) {
    this.root = root;
    this.rows = [];
  }

  setRows(rows) {
    this.rows = rows;
    this.render();
  }

  render() {
    const head = ['Instalment no', 'Fleet ref', 'Cancelled flag', 'Reserve amount', 'Updated ts', 'Vessel name'].map((h) => `<th>${h}</th>`).join('');
    const body = this.rows.map((r) => `<tr><td>${r.instalmentNo ?? ''}</td><td>${r.fleetRef ?? ''}</td><td>${r.cancelledFlag ?? ''}</td><td>${r.reserveAmount ?? ''}</td><td>${r.updatedTs ?? ''}</td><td>${r.vesselName ?? ''}</td></tr>`).join('');
    this.root.innerHTML = `<table class="qnm-grid"><thead><tr>${head}</tr></thead><tbody>${body}</tbody></table>`;
  }
}

export function isFleetInstalmentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetInstalmentWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


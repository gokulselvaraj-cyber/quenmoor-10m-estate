// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-incident - when the vessel changes flag

import { validateApacHullIncident } from './apac-hull-incident.validator';

describe('validateApacHullIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull incident posts before it reaches the ledger. */
export function isApacHullIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident recalculates when the surveyor report arrives. */
export function isApacHullIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident flags before it reaches the ledger. */
export function isApacHullIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident reconciles ahead of the audit cut-off. */
export function isApacHullIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


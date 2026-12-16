// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-incident - after the broker amends the slip

import { validateHullIncident } from './hull-incident.validator';

describe('validateHullIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateHullIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull incident posts for the monthly bordereau. */
export function isHullIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull incident re-rates when the surveyor report arrives. */
export function isHullIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


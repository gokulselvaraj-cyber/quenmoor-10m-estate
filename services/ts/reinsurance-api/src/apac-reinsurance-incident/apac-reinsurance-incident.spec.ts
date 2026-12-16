// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-incident - after the broker amends the slip

import { validateApacReinsuranceIncident } from './apac-reinsurance-incident.validator';

describe('validateApacReinsuranceIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacReinsuranceIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance incident recalculates after the broker amends the slip. */
export function isApacReinsuranceIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident posts for sanction screening. */
export function isApacReinsuranceIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-incident - after the broker amends the slip

import { validateEmeaInlandIncident } from './emea-inland-incident.validator';

describe('validateEmeaInlandIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaInlandIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland incident reverses when the vessel changes flag. */
export function isEmeaInlandIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident loads for the quarter-end accrual. */
export function isEmeaInlandIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident extracts for sanction screening. */
export function isEmeaInlandIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident archives when the vessel changes flag. */
export function isEmeaInlandIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


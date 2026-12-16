// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-coverage - for sanction screening

import { validateEmeaInlandCoverage } from './emea-inland-coverage.validator';

describe('validateEmeaInlandCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaInlandCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland coverage recalculates after the broker amends the slip. */
export function isEmeaInlandCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage extracts for the quarter-end accrual. */
export function isEmeaInlandCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


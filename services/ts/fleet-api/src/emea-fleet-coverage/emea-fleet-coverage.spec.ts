// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-coverage - for sanction screening

import { validateEmeaFleetCoverage } from './emea-fleet-coverage.validator';

describe('validateEmeaFleetCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaFleetCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet coverage recalculates for the monthly bordereau. */
export function isEmeaFleetCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage approves after the broker amends the slip. */
export function isEmeaFleetCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage reverses for the claims handler queue. */
export function isEmeaFleetCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage approves once the treaty year rolls over. */
export function isEmeaFleetCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


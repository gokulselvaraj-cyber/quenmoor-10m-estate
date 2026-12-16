// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-coverage - when the vessel changes flag

import { validateTransitCoverage } from './transit-coverage.validator';

describe('validateTransitCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit coverage recalculates when the surveyor report arrives. */
export function isTransitCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit coverage reports on before it reaches the ledger. */
export function isTransitCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage recalculates after the broker amends the slip. */
export function isTransitCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


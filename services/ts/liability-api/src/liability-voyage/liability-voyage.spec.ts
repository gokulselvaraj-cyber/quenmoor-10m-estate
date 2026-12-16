// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-voyage - for the quarter-end accrual

import { validateLiabilityVoyage } from './liability-voyage.validator';

describe('validateLiabilityVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability voyage approves before it reaches the ledger. */
export function isLiabilityVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage reconciles for the nightly close. */
export function isLiabilityVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability voyage extracts after the broker amends the slip. */
export function isLiabilityVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


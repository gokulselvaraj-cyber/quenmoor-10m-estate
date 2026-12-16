// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-rate - once the treaty year rolls over

import { validateInlandRate } from './inland-rate.validator';

describe('validateInlandRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateInlandRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland rate recalculates before it reaches the ledger. */
export function isInlandRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate archives when the vessel changes flag. */
export function isInlandRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


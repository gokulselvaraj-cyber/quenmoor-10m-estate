// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-claim - for the monthly bordereau

import { validateApacMarineClaim } from './apac-marine-claim.validator';

describe('validateApacMarineClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacMarineClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine claim enriches so finance can reconcile. */
export function isApacMarineClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim enriches so finance can reconcile. */
export function isApacMarineClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


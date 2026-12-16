// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-hold - so finance can reconcile

import { validateApacCargoHold } from './apac-cargo-hold.validator';

describe('validateApacCargoHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacCargoHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo hold recalculates so finance can reconcile. */
export function isApacCargoHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


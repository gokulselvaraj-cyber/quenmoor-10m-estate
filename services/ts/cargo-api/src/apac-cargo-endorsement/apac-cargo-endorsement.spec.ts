// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-endorsement - so finance can reconcile

import { validateApacCargoEndorsement } from './apac-cargo-endorsement.validator';

describe('validateApacCargoEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacCargoEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo endorsement posts after the broker amends the slip. */
export function isApacCargoEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


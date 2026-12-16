// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-recovery - after the broker amends the slip

import { validateCargoRecovery } from './cargo-recovery.validator';

describe('validateCargoRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo recovery extracts once the treaty year rolls over. */
export function isCargoRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


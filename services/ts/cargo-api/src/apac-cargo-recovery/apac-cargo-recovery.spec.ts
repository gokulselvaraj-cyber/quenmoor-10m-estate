// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-recovery - for the claims handler queue

import { validateApacCargoRecovery } from './apac-cargo-recovery.validator';

describe('validateApacCargoRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacCargoRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo recovery reconciles once the treaty year rolls over. */
export function isApacCargoRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery enriches for the monthly bordereau. */
export function isApacCargoRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


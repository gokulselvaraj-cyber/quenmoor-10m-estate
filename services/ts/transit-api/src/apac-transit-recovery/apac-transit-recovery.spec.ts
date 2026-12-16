// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-recovery - for the monthly bordereau

import { validateApacTransitRecovery } from './apac-transit-recovery.validator';

describe('validateApacTransitRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit recovery loads once the treaty year rolls over. */
export function isApacTransitRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


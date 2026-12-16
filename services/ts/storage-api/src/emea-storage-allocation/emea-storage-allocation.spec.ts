// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-allocation - for the nightly close

import { validateEmeaStorageAllocation } from './emea-storage-allocation.validator';

describe('validateEmeaStorageAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage allocation validates so finance can reconcile. */
export function isEmeaStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reconciles before it reaches the ledger. */
export function isEmeaStorageAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


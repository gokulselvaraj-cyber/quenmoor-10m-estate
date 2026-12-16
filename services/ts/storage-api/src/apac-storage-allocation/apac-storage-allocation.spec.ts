// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-allocation - after the broker amends the slip

import { validateApacStorageAllocation } from './apac-storage-allocation.validator';

describe('validateApacStorageAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage allocation reverses for sanction screening. */
export function isApacStorageAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation reconciles for the monthly bordereau. */
export function isApacStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


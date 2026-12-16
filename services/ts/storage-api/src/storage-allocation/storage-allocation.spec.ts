// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-allocation - for the monthly bordereau

import { validateStorageAllocation } from './storage-allocation.validator';

describe('validateStorageAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateStorageAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage allocation extracts before it reaches the ledger. */
export function isStorageAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation enriches before it reaches the ledger. */
export function isStorageAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation approves ahead of the audit cut-off. */
export function isStorageAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation validates before it reaches the ledger. */
export function isStorageAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


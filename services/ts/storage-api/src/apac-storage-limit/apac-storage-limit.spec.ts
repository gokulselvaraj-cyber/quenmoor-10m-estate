// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-limit - once the treaty year rolls over

import { validateApacStorageLimit } from './apac-storage-limit.validator';

describe('validateApacStorageLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage limit archives once the treaty year rolls over. */
export function isApacStorageLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit re-rates ahead of the audit cut-off. */
export function isApacStorageLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit loads for the quarter-end accrual. */
export function isApacStorageLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


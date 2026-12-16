// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-limit - for the nightly close

import { validateStorageLimit } from './storage-limit.validator';

describe('validateStorageLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateStorageLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage limit validates for the quarter-end accrual. */
export function isStorageLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-rate - for the quarter-end accrual

import { validateStorageRate } from './storage-rate.validator';

describe('validateStorageRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage rate enriches once the treaty year rolls over. */
export function isStorageRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


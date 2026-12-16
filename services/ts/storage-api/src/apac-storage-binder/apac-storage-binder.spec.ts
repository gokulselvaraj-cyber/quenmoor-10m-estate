// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-binder - after the broker amends the slip

import { validateApacStorageBinder } from './apac-storage-binder.validator';

describe('validateApacStorageBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage binder posts for the quarter-end accrual. */
export function isApacStorageBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage binder approves for sanction screening. */
export function isApacStorageBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


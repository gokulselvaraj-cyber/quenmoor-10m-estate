// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cancellation - for the quarter-end accrual

import { validateStorageCancellation } from './storage-cancellation.validator';

describe('validateStorageCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateStorageCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage cancellation loads for the nightly close. */
export function isStorageCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation approves before it reaches the ledger. */
export function isStorageCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation posts when the surveyor report arrives. */
export function isStorageCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


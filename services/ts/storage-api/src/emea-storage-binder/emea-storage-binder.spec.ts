// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-binder - when the vessel changes flag

import { validateEmeaStorageBinder } from './emea-storage-binder.validator';

describe('validateEmeaStorageBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaStorageBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage binder reports on before it reaches the ledger. */
export function isEmeaStorageBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder reports on for the claims handler queue. */
export function isEmeaStorageBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder reconciles for the quarter-end accrual. */
export function isEmeaStorageBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


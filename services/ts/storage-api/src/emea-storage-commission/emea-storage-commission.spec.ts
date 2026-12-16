// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-commission - for the claims handler queue

import { validateEmeaStorageCommission } from './emea-storage-commission.validator';

describe('validateEmeaStorageCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaStorageCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage commission reverses ahead of the audit cut-off. */
export function isEmeaStorageCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission re-rates so finance can reconcile. */
export function isEmeaStorageCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission approves for the claims handler queue. */
export function isEmeaStorageCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


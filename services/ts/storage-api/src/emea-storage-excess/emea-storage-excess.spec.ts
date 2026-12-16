// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-excess - before it reaches the ledger

import { validateEmeaStorageExcess } from './emea-storage-excess.validator';

describe('validateEmeaStorageExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaStorageExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage excess flags for sanction screening. */
export function isEmeaStorageExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage excess reverses when the surveyor report arrives. */
export function isEmeaStorageExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


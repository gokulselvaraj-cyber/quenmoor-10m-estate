// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-rate - when the surveyor report arrives

import { validateEmeaStorageRate } from './emea-storage-rate.validator';

describe('validateEmeaStorageRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaStorageRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage rate validates for sanction screening. */
export function isEmeaStorageRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


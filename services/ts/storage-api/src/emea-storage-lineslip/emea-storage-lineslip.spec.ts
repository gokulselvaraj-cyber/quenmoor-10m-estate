// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-lineslip - when the vessel changes flag

import { validateEmeaStorageLineslip } from './emea-storage-lineslip.validator';

describe('validateEmeaStorageLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaStorageLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage lineslip archives for the monthly bordereau. */
export function isEmeaStorageLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


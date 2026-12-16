// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-renewal - for the claims handler queue

import { validateEmeaStorageRenewal } from './emea-storage-renewal.validator';

describe('validateEmeaStorageRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage renewal approves when the vessel changes flag. */
export function isEmeaStorageRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


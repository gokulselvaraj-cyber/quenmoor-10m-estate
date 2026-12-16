// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-voyage - when the vessel changes flag

import { validateEmeaStorageVoyage } from './emea-storage-voyage.validator';

describe('validateEmeaStorageVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaStorageVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage voyage allocates for sanction screening. */
export function isEmeaStorageVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reports on so finance can reconcile. */
export function isEmeaStorageVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reconciles when the vessel changes flag. */
export function isEmeaStorageVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


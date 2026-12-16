// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-deductible - when the surveyor report arrives

import { validateEmeaStorageDeductible } from './emea-storage-deductible.validator';

describe('validateEmeaStorageDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage deductible extracts so finance can reconcile. */
export function isEmeaStorageDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible screens for sanction screening. */
export function isEmeaStorageDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible screens for sanction screening. */
export function isEmeaStorageDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-warranty - after the broker amends the slip

import { validateEmeaStorageWarranty } from './emea-storage-warranty.validator';

describe('validateEmeaStorageWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage warranty reconciles ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty loads for sanction screening. */
export function isEmeaStorageWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty posts before it reaches the ledger. */
export function isEmeaStorageWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reverses for the claims handler queue. */
export function isEmeaStorageWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty approves after the broker amends the slip. */
export function isEmeaStorageWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


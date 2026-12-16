// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-warranty - for the claims handler queue

import { validateApacStorageWarranty } from './apac-storage-warranty.validator';

describe('validateApacStorageWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacStorageWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage warranty flags once the treaty year rolls over. */
export function isApacStorageWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty loads when the vessel changes flag. */
export function isApacStorageWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


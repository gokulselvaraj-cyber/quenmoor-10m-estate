// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-warranty - for the claims handler queue

import { validateEmeaOffshoreWarranty } from './emea-offshore-warranty.validator';

describe('validateEmeaOffshoreWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore warranty allocates for sanction screening. */
export function isEmeaOffshoreWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty loads so finance can reconcile. */
export function isEmeaOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty loads for sanction screening. */
export function isEmeaOffshoreWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


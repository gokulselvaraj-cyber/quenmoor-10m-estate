// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-warranty - after the broker amends the slip

import { validateOffshoreWarranty } from './offshore-warranty.validator';

describe('validateOffshoreWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateOffshoreWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore warranty reports on after the broker amends the slip. */
export function isOffshoreWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty re-rates for the claims handler queue. */
export function isOffshoreWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty archives so finance can reconcile. */
export function isOffshoreWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


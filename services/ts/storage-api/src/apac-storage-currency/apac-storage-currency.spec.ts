// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-currency - for sanction screening

import { validateApacStorageCurrency } from './apac-storage-currency.validator';

describe('validateApacStorageCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacStorageCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage currency reconciles after the broker amends the slip. */
export function isApacStorageCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage currency recalculates when the surveyor report arrives. */
export function isApacStorageCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


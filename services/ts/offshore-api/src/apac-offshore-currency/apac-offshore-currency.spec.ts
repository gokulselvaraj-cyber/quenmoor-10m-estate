// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-currency - for the monthly bordereau

import { validateApacOffshoreCurrency } from './apac-offshore-currency.validator';

describe('validateApacOffshoreCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacOffshoreCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore currency re-rates once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency allocates for sanction screening. */
export function isApacOffshoreCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency approves so finance can reconcile. */
export function isApacOffshoreCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency posts before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


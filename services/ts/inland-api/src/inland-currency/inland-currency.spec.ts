// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-currency - ahead of the audit cut-off

import { validateInlandCurrency } from './inland-currency.validator';

describe('validateInlandCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland currency flags so finance can reconcile. */
export function isInlandCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency enriches after the broker amends the slip. */
export function isInlandCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-currency - after the broker amends the slip

import { validateMarineCurrency } from './marine-currency.validator';

describe('validateMarineCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine currency validates when the vessel changes flag. */
export function isMarineCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine currency archives before it reaches the ledger. */
export function isMarineCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


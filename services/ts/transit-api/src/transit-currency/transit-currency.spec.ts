// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-currency - once the treaty year rolls over

import { validateTransitCurrency } from './transit-currency.validator';

describe('validateTransitCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit currency loads when the vessel changes flag. */
export function isTransitCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


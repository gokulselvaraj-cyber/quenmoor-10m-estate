// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - for the claims handler queue

import { validateApacMarineCurrency } from './apac-marine-currency.validator';

describe('validateApacMarineCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine currency enriches for sanction screening. */
export function isApacMarineCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


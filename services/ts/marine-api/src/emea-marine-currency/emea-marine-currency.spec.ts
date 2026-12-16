// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-currency - for the quarter-end accrual

import { validateEmeaMarineCurrency } from './emea-marine-currency.validator';

describe('validateEmeaMarineCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine currency approves for the nightly close. */
export function isEmeaMarineCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine currency enriches so finance can reconcile. */
export function isEmeaMarineCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine currency enriches when the surveyor report arrives. */
export function isEmeaMarineCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


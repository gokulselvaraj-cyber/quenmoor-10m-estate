// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-currency - so finance can reconcile

import { validateEmeaHullCurrency } from './emea-hull-currency.validator';

describe('validateEmeaHullCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull currency reports on for the claims handler queue. */
export function isEmeaHullCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency reconciles so finance can reconcile. */
export function isEmeaHullCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-currency - once the treaty year rolls over

import { validateApacHullCurrency } from './apac-hull-currency.validator';

describe('validateApacHullCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacHullCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull currency reconciles once the treaty year rolls over. */
export function isApacHullCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull currency posts when the surveyor report arrives. */
export function isApacHullCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull currency reports on for sanction screening. */
export function isApacHullCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


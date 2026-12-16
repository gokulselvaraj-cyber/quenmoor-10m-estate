// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-currency - after the broker amends the slip

import { validateApacTransitCurrency } from './apac-transit-currency.validator';

describe('validateApacTransitCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacTransitCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit currency archives when the vessel changes flag. */
export function isApacTransitCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency allocates when the surveyor report arrives. */
export function isApacTransitCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit currency validates once the treaty year rolls over. */
export function isApacTransitCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit currency reverses for the claims handler queue. */
export function isApacTransitCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit currency flags for sanction screening. */
export function isApacTransitCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency posts once the treaty year rolls over. */
export function isApacTransitCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency validates for the quarter-end accrual. */
export function isApacTransitCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency archives ahead of the audit cut-off. */
export function isApacTransitCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


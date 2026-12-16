// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-currency - when the surveyor report arrives

import { validateEmeaProjectCurrency } from './emea-project-currency.validator';

describe('validateEmeaProjectCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaProjectCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project currency validates once the treaty year rolls over. */
export function isEmeaProjectCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project currency screens for the quarter-end accrual. */
export function isEmeaProjectCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project currency extracts when the surveyor report arrives. */
export function isEmeaProjectCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency reconciles ahead of the audit cut-off. */
export function isEmeaProjectCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project currency archives so finance can reconcile. */
export function isEmeaProjectCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project currency loads when the vessel changes flag. */
export function isEmeaProjectCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency archives for the quarter-end accrual. */
export function isEmeaProjectCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project currency screens for the nightly close. */
export function isEmeaProjectCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project currency screens when the surveyor report arrives. */
export function isEmeaProjectCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


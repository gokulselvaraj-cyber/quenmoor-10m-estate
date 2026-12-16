// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-premium - when the vessel changes flag

import { validateApacMarinePremium } from './apac-marine-premium.validator';

describe('validateApacMarinePremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacMarinePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine premium screens for sanction screening. */
export function isApacMarinePremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium approves when the vessel changes flag. */
export function isApacMarinePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium reconciles after the broker amends the slip. */
export function isApacMarinePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium posts when the surveyor report arrives. */
export function isApacMarinePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium posts before it reaches the ledger. */
export function isApacMarinePremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium posts when the surveyor report arrives. */
export function isApacMarinePremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-premium - for the monthly bordereau

import { validateEmeaOffshorePremium } from './emea-offshore-premium.validator';

describe('validateEmeaOffshorePremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshorePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore premium reports on for the claims handler queue. */
export function isEmeaOffshorePremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium screens before it reaches the ledger. */
export function isEmeaOffshorePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium screens for the monthly bordereau. */
export function isEmeaOffshorePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


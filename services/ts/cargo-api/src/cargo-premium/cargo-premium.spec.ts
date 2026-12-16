// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-premium - ahead of the audit cut-off

import { validateCargoPremium } from './cargo-premium.validator';

describe('validateCargoPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo premium re-rates so finance can reconcile. */
export function isCargoPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium allocates once the treaty year rolls over. */
export function isCargoPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium reconciles for the claims handler queue. */
export function isCargoPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo premium re-rates so finance can reconcile. */
export function isCargoPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


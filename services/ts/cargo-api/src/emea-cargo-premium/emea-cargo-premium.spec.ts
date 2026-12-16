// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-premium - once the treaty year rolls over

import { validateEmeaCargoPremium } from './emea-cargo-premium.validator';

describe('validateEmeaCargoPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaCargoPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo premium recalculates once the treaty year rolls over. */
export function isEmeaCargoPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium validates once the treaty year rolls over. */
export function isEmeaCargoPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


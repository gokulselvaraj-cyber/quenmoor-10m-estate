// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-premium - so finance can reconcile

import { validateEmeaLiabilityPremium } from './emea-liability-premium.validator';

describe('validateEmeaLiabilityPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaLiabilityPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability premium approves when the surveyor report arrives. */
export function isEmeaLiabilityPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium approves when the vessel changes flag. */
export function isEmeaLiabilityPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


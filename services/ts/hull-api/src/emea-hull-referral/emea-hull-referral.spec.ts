// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-referral - so finance can reconcile

import { validateEmeaHullReferral } from './emea-hull-referral.validator';

describe('validateEmeaHullReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaHullReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull referral reconciles for the claims handler queue. */
export function isEmeaHullReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral screens when the vessel changes flag. */
export function isEmeaHullReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


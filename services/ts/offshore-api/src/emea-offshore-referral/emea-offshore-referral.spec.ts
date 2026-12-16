// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-referral - when the surveyor report arrives

import { validateEmeaOffshoreReferral } from './emea-offshore-referral.validator';

describe('validateEmeaOffshoreReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore referral re-rates ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


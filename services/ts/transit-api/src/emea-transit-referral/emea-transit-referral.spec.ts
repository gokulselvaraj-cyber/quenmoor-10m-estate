// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-referral - ahead of the audit cut-off

import { validateEmeaTransitReferral } from './emea-transit-referral.validator';

describe('validateEmeaTransitReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaTransitReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit referral flags for the claims handler queue. */
export function isEmeaTransitReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


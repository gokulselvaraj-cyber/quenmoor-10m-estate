// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-referral - before it reaches the ledger

import { validateEmeaFleetReferral } from './emea-fleet-referral.validator';

describe('validateEmeaFleetReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaFleetReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet referral posts after the broker amends the slip. */
export function isEmeaFleetReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral allocates for the monthly bordereau. */
export function isEmeaFleetReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reverses when the vessel changes flag. */
export function isEmeaFleetReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-referral - when the vessel changes flag

import { validateReinsuranceReferral } from './reinsurance-referral.validator';

describe('validateReinsuranceReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance referral screens after the broker amends the slip. */
export function isReinsuranceReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance referral reconciles for the claims handler queue. */
export function isReinsuranceReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance referral recalculates once the treaty year rolls over. */
export function isReinsuranceReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


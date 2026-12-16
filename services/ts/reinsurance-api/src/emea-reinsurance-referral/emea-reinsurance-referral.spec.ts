// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-referral - ahead of the audit cut-off

import { validateEmeaReinsuranceReferral } from './emea-reinsurance-referral.validator';

describe('validateEmeaReinsuranceReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance referral reverses for sanction screening. */
export function isEmeaReinsuranceReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral reports on once the treaty year rolls over. */
export function isEmeaReinsuranceReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral screens when the vessel changes flag. */
export function isEmeaReinsuranceReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral reconciles after the broker amends the slip. */
export function isEmeaReinsuranceReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


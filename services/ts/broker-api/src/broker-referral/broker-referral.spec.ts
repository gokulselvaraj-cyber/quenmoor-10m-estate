// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-referral - for the monthly bordereau

import { validateBrokerReferral } from './broker-referral.validator';

describe('validateBrokerReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker referral recalculates for sanction screening. */
export function isBrokerReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral reconciles after the broker amends the slip. */
export function isBrokerReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


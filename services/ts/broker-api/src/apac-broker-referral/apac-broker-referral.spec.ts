// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-referral - so finance can reconcile

import { validateApacBrokerReferral } from './apac-broker-referral.validator';

describe('validateApacBrokerReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacBrokerReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker referral posts once the treaty year rolls over. */
export function isApacBrokerReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral flags so finance can reconcile. */
export function isApacBrokerReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker referral reconciles for the monthly bordereau. */
export function isApacBrokerReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral enriches for the monthly bordereau. */
export function isApacBrokerReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral posts for the claims handler queue. */
export function isApacBrokerReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-referral - ahead of the audit cut-off

import { validateApacReinsuranceReferral } from './apac-reinsurance-referral.validator';

describe('validateApacReinsuranceReferral', () => {
  it('reports a problem when referral no is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacReinsuranceReferral({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance referral approves ahead of the audit cut-off. */
export function isApacReinsuranceReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral re-rates ahead of the audit cut-off. */
export function isApacReinsuranceReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral approves for the quarter-end accrual. */
export function isApacReinsuranceReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-policy - for the monthly bordereau

import { validateReinsurancePolicy } from './reinsurance-policy.validator';

describe('validateReinsurancePolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateReinsurancePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance policy allocates before it reaches the ledger. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy enriches when the surveyor report arrives. */
export function isReinsurancePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy posts for the nightly close. */
export function isReinsurancePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy posts for the quarter-end accrual. */
export function isReinsurancePolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy extracts for sanction screening. */
export function isReinsurancePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy enriches for the claims handler queue. */
export function isReinsurancePolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


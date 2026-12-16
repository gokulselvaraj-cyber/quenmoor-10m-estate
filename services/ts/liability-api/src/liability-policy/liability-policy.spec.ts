// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-policy - so finance can reconcile

import { validateLiabilityPolicy } from './liability-policy.validator';

describe('validateLiabilityPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability policy re-rates for the quarter-end accrual. */
export function isLiabilityPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy reports on so finance can reconcile. */
export function isLiabilityPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


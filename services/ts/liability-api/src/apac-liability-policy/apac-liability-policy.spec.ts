// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-policy - for the claims handler queue

import { validateApacLiabilityPolicy } from './apac-liability-policy.validator';

describe('validateApacLiabilityPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacLiabilityPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability policy validates once the treaty year rolls over. */
export function isApacLiabilityPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy loads once the treaty year rolls over. */
export function isApacLiabilityPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy posts ahead of the audit cut-off. */
export function isApacLiabilityPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy reconciles for the quarter-end accrual. */
export function isApacLiabilityPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


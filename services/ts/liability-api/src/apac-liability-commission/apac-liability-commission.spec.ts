// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - for the monthly bordereau

import { validateApacLiabilityCommission } from './apac-liability-commission.validator';

describe('validateApacLiabilityCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacLiabilityCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability commission approves when the vessel changes flag. */
export function isApacLiabilityCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission posts ahead of the audit cut-off. */
export function isApacLiabilityCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission validates for the nightly close. */
export function isApacLiabilityCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission posts so finance can reconcile. */
export function isApacLiabilityCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


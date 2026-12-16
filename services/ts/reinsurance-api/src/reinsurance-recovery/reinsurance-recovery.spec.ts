// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-recovery - for the monthly bordereau

import { validateReinsuranceRecovery } from './reinsurance-recovery.validator';

describe('validateReinsuranceRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateReinsuranceRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance recovery reconciles when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery validates ahead of the audit cut-off. */
export function isReinsuranceRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery posts for the nightly close. */
export function isReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery recalculates so finance can reconcile. */
export function isReinsuranceRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery validates when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery posts for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery posts before it reaches the ledger. */
export function isReinsuranceRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery flags after the broker amends the slip. */
export function isReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery approves for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


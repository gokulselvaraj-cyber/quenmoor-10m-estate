// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reconciliation - when the vessel changes flag

import { validateInlandReconciliation } from './inland-reconciliation.validator';

describe('validateInlandReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland reconciliation loads for the monthly bordereau. */
export function isInlandReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reconciliation flags after the broker amends the slip. */
export function isInlandReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reconciles when the vessel changes flag. */
export function isInlandReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reconciles for the nightly close. */
export function isInlandReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reports on before it reaches the ledger. */
export function isInlandReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation allocates for the monthly bordereau. */
export function isInlandReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reconciles when the surveyor report arrives. */
export function isInlandReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation flags so finance can reconcile. */
export function isInlandReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reconciliation extracts after the broker amends the slip. */
export function isInlandReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reconciliation validates when the vessel changes flag. */
export function isInlandReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation posts before it reaches the ledger. */
export function isInlandReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


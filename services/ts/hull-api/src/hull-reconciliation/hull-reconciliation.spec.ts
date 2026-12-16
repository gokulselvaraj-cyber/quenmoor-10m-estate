// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reconciliation - when the surveyor report arrives

import { validateHullReconciliation } from './hull-reconciliation.validator';

describe('validateHullReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull reconciliation screens for the quarter-end accrual. */
export function isHullReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reconciliation re-rates for the nightly close. */
export function isHullReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reconciles so finance can reconcile. */
export function isHullReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


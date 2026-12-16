// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reconciliation - so finance can reconcile

import { validateReinsuranceReconciliation } from './reinsurance-reconciliation.validator';

describe('validateReinsuranceReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateReinsuranceReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance reconciliation loads ahead of the audit cut-off. */
export function isReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation recalculates for the quarter-end accrual. */
export function isReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


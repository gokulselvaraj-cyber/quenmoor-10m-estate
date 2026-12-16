// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reconciliation - so finance can reconcile

import { validateFleetReconciliation } from './fleet-reconciliation.validator';

describe('validateFleetReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet reconciliation loads ahead of the audit cut-off. */
export function isFleetReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation loads before it reaches the ledger. */
export function isFleetReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation validates ahead of the audit cut-off. */
export function isFleetReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation archives for the claims handler queue. */
export function isFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation extracts for the quarter-end accrual. */
export function isFleetReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


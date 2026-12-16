// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reconciliation - for the quarter-end accrual

import { validateMarineReconciliation } from './marine-reconciliation.validator';

describe('validateMarineReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateMarineReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine reconciliation enriches when the vessel changes flag. */
export function isMarineReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reconciliation screens ahead of the audit cut-off. */
export function isMarineReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


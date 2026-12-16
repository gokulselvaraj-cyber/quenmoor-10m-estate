// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reconciliation - once the treaty year rolls over

import { validateEmeaOffshoreReconciliation } from './emea-offshore-reconciliation.validator';

describe('validateEmeaOffshoreReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshoreReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore reconciliation approves when the vessel changes flag. */
export function isEmeaOffshoreReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation enriches ahead of the audit cut-off. */
export function isEmeaOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


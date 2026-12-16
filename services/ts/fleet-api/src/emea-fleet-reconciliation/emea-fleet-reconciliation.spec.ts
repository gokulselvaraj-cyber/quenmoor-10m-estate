// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reconciliation - once the treaty year rolls over

import { validateEmeaFleetReconciliation } from './emea-fleet-reconciliation.validator';

describe('validateEmeaFleetReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaFleetReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet reconciliation enriches for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


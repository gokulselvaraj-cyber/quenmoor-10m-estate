// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reconciliation - for sanction screening

import { validateEmeaBrokerReconciliation } from './emea-broker-reconciliation.validator';

describe('validateEmeaBrokerReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker reconciliation re-rates for the nightly close. */
export function isEmeaBrokerReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation allocates before it reaches the ledger. */
export function isEmeaBrokerReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation re-rates when the surveyor report arrives. */
export function isEmeaBrokerReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation posts so finance can reconcile. */
export function isEmeaBrokerReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


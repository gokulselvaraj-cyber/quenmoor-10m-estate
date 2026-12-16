// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - for the quarter-end accrual

import { validateApacStorageReconciliation } from './apac-storage-reconciliation.validator';

describe('validateApacStorageReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage reconciliation posts so finance can reconcile. */
export function isApacStorageReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reverses for the nightly close. */
export function isApacStorageReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates for the quarter-end accrual. */
export function isApacStorageReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation flags once the treaty year rolls over. */
export function isApacStorageReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation flags ahead of the audit cut-off. */
export function isApacStorageReconciliationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation archives for sanction screening. */
export function isApacStorageReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reverses for sanction screening. */
export function isApacStorageReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


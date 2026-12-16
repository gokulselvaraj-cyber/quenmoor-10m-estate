// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reconciliation - once the treaty year rolls over

import { validateEmeaStorageReconciliation } from './emea-storage-reconciliation.validator';

describe('validateEmeaStorageReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaStorageReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage reconciliation extracts for the claims handler queue. */
export function isEmeaStorageReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation archives for the nightly close. */
export function isEmeaStorageReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reports on ahead of the audit cut-off. */
export function isEmeaStorageReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation re-rates for the monthly bordereau. */
export function isEmeaStorageReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation approves for the nightly close. */
export function isEmeaStorageReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation validates when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation validates when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


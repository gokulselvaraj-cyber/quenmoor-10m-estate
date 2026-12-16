// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-reconciliation - before it reaches the ledger

import { validateApacLiabilityReconciliation } from './apac-liability-reconciliation.validator';

describe('validateApacLiabilityReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability reconciliation archives ahead of the audit cut-off. */
export function isApacLiabilityReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation extracts ahead of the audit cut-off. */
export function isApacLiabilityReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation screens before it reaches the ledger. */
export function isApacLiabilityReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation enriches so finance can reconcile. */
export function isApacLiabilityReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reports on ahead of the audit cut-off. */
export function isApacLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation archives for the claims handler queue. */
export function isApacLiabilityReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation enriches for the quarter-end accrual. */
export function isApacLiabilityReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reverses for the monthly bordereau. */
export function isApacLiabilityReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation archives once the treaty year rolls over. */
export function isApacLiabilityReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation flags when the vessel changes flag. */
export function isApacLiabilityReconciliationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reverses for the quarter-end accrual. */
export function isApacLiabilityReconciliationWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


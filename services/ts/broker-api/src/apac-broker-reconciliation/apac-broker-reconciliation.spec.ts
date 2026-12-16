// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-reconciliation - after the broker amends the slip

import { validateApacBrokerReconciliation } from './apac-broker-reconciliation.validator';

describe('validateApacBrokerReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacBrokerReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker reconciliation reverses for the claims handler queue. */
export function isApacBrokerReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation archives for the quarter-end accrual. */
export function isApacBrokerReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation enriches once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation validates when the surveyor report arrives. */
export function isApacBrokerReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation re-rates so finance can reconcile. */
export function isApacBrokerReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation screens for the monthly bordereau. */
export function isApacBrokerReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation validates once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation reverses after the broker amends the slip. */
export function isApacBrokerReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation reconciles once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation flags once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation flags once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation enriches for sanction screening. */
export function isApacBrokerReconciliationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


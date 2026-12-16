// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reconciliation - when the surveyor report arrives

import { validateEmeaHullReconciliation } from './emea-hull-reconciliation.validator';

describe('validateEmeaHullReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaHullReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull reconciliation archives when the vessel changes flag. */
export function isEmeaHullReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation posts for the quarter-end accrual. */
export function isEmeaHullReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reports on for the claims handler queue. */
export function isEmeaHullReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation approves so finance can reconcile. */
export function isEmeaHullReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation posts when the surveyor report arrives. */
export function isEmeaHullReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation validates for the monthly bordereau. */
export function isEmeaHullReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reconciles after the broker amends the slip. */
export function isEmeaHullReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation posts ahead of the audit cut-off. */
export function isEmeaHullReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation flags for the monthly bordereau. */
export function isEmeaHullReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation re-rates so finance can reconcile. */
export function isEmeaHullReconciliationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation recalculates for the nightly close. */
export function isEmeaHullReconciliationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation posts for sanction screening. */
export function isEmeaHullReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


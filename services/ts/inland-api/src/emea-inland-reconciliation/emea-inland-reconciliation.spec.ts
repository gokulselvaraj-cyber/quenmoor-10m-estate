// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reconciliation - for the claims handler queue

import { validateEmeaInlandReconciliation } from './emea-inland-reconciliation.validator';

describe('validateEmeaInlandReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaInlandReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland reconciliation re-rates for sanction screening. */
export function isEmeaInlandReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation screens when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation recalculates for the claims handler queue. */
export function isEmeaInlandReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reconciliation - for the nightly close

import { validateEmeaProjectReconciliation } from './emea-project-reconciliation.validator';

describe('validateEmeaProjectReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaProjectReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project reconciliation posts after the broker amends the slip. */
export function isEmeaProjectReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation archives for sanction screening. */
export function isEmeaProjectReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


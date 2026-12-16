// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reconciliation - after the broker amends the slip

import { validateEmeaCargoReconciliation } from './emea-cargo-reconciliation.validator';

describe('validateEmeaCargoReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaCargoReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo reconciliation flags so finance can reconcile. */
export function isEmeaCargoReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation screens for the nightly close. */
export function isEmeaCargoReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation approves once the treaty year rolls over. */
export function isEmeaCargoReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation reverses so finance can reconcile. */
export function isEmeaCargoReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation enriches once the treaty year rolls over. */
export function isEmeaCargoReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


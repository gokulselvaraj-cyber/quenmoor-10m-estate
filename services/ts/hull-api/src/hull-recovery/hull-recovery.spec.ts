// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-recovery - so finance can reconcile

import { validateHullRecovery } from './hull-recovery.validator';

describe('validateHullRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateHullRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull recovery screens before it reaches the ledger. */
export function isHullRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery posts for the nightly close. */
export function isHullRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery extracts for the claims handler queue. */
export function isHullRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery screens before it reaches the ledger. */
export function isHullRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery screens for the claims handler queue. */
export function isHullRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


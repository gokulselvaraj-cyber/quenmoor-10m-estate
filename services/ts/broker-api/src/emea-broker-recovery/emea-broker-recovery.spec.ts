// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-recovery - after the broker amends the slip

import { validateEmeaBrokerRecovery } from './emea-broker-recovery.validator';

describe('validateEmeaBrokerRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker recovery validates so finance can reconcile. */
export function isEmeaBrokerRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery extracts for the nightly close. */
export function isEmeaBrokerRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery screens when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery validates before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reports on after the broker amends the slip. */
export function isEmeaBrokerRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery recalculates for the claims handler queue. */
export function isEmeaBrokerRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery recalculates before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


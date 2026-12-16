// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - when the vessel changes flag

import { validateEmeaOffshoreRecovery } from './emea-offshore-recovery.validator';

describe('validateEmeaOffshoreRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore recovery extracts so finance can reconcile. */
export function isEmeaOffshoreRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery screens once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reconciles so finance can reconcile. */
export function isEmeaOffshoreRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery recalculates when the surveyor report arrives. */
export function isEmeaOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery allocates when the vessel changes flag. */
export function isEmeaOffshoreRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reports on when the surveyor report arrives. */
export function isEmeaOffshoreRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


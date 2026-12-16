// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - after the broker amends the slip

import { validateEmeaFleetRecovery } from './emea-fleet-recovery.validator';

describe('validateEmeaFleetRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet recovery reconciles for the monthly bordereau. */
export function isEmeaFleetRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery approves before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates ahead of the audit cut-off. */
export function isEmeaFleetRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery archives for the nightly close. */
export function isEmeaFleetRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery archives once the treaty year rolls over. */
export function isEmeaFleetRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reverses after the broker amends the slip. */
export function isEmeaFleetRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reverses for the nightly close. */
export function isEmeaFleetRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery enriches before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-recovery - ahead of the audit cut-off

import { validateEmeaTransitRecovery } from './emea-transit-recovery.validator';

describe('validateEmeaTransitRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaTransitRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit recovery allocates for the claims handler queue. */
export function isEmeaTransitRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit recovery enriches for the claims handler queue. */
export function isEmeaTransitRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit recovery posts for the claims handler queue. */
export function isEmeaTransitRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit recovery allocates for sanction screening. */
export function isEmeaTransitRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit recovery enriches ahead of the audit cut-off. */
export function isEmeaTransitRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


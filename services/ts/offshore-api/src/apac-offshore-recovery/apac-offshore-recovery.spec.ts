// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-recovery - for sanction screening

import { validateApacOffshoreRecovery } from './apac-offshore-recovery.validator';

describe('validateApacOffshoreRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacOffshoreRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore recovery allocates for the claims handler queue. */
export function isApacOffshoreRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery enriches so finance can reconcile. */
export function isApacOffshoreRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery enriches for the quarter-end accrual. */
export function isApacOffshoreRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


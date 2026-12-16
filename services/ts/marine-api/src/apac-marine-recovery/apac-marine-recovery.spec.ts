// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-recovery - before it reaches the ledger

import { validateApacMarineRecovery } from './apac-marine-recovery.validator';

describe('validateApacMarineRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacMarineRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine recovery validates when the surveyor report arrives. */
export function isApacMarineRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine recovery reports on for the monthly bordereau. */
export function isApacMarineRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery flags for the nightly close. */
export function isApacMarineRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery reconciles for the quarter-end accrual. */
export function isApacMarineRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


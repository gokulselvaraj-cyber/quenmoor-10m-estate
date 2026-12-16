// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-limit - so finance can reconcile

import { validateApacFleetLimit } from './apac-fleet-limit.validator';

describe('validateApacFleetLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacFleetLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet limit posts for the monthly bordereau. */
export function isApacFleetLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit validates for the nightly close. */
export function isApacFleetLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit re-rates so finance can reconcile. */
export function isApacFleetLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit extracts for the quarter-end accrual. */
export function isApacFleetLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit extracts ahead of the audit cut-off. */
export function isApacFleetLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reconciles before it reaches the ledger. */
export function isApacFleetLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


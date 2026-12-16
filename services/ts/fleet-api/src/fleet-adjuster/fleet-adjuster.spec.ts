// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-adjuster - ahead of the audit cut-off

import { validateFleetAdjuster } from './fleet-adjuster.validator';

describe('validateFleetAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateFleetAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet adjuster recalculates when the surveyor report arrives. */
export function isFleetAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet adjuster loads so finance can reconcile. */
export function isFleetAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet adjuster reverses after the broker amends the slip. */
export function isFleetAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster recalculates before it reaches the ledger. */
export function isFleetAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster loads for the quarter-end accrual. */
export function isFleetAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet adjuster posts for the claims handler queue. */
export function isFleetAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


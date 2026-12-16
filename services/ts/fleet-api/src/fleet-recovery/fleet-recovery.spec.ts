// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-recovery - once the treaty year rolls over

import { validateFleetRecovery } from './fleet-recovery.validator';

describe('validateFleetRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateFleetRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet recovery approves for the quarter-end accrual. */
export function isFleetRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery reports on after the broker amends the slip. */
export function isFleetRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery loads after the broker amends the slip. */
export function isFleetRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery loads so finance can reconcile. */
export function isFleetRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery approves for the quarter-end accrual. */
export function isFleetRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery loads for the claims handler queue. */
export function isFleetRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery flags so finance can reconcile. */
export function isFleetRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


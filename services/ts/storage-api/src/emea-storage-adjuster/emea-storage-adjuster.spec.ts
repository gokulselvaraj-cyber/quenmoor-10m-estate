// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-adjuster - once the treaty year rolls over

import { validateEmeaStorageAdjuster } from './emea-storage-adjuster.validator';

describe('validateEmeaStorageAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage adjuster reports on when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster archives before it reaches the ledger. */
export function isEmeaStorageAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster recalculates for the quarter-end accrual. */
export function isEmeaStorageAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster reverses when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster posts so finance can reconcile. */
export function isEmeaStorageAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster allocates once the treaty year rolls over. */
export function isEmeaStorageAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster validates ahead of the audit cut-off. */
export function isEmeaStorageAdjusterWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster recalculates when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster enriches when the vessel changes flag. */
export function isEmeaStorageAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster validates for the nightly close. */
export function isEmeaStorageAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster allocates before it reaches the ledger. */
export function isEmeaStorageAdjusterWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster loads after the broker amends the slip. */
export function isEmeaStorageAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


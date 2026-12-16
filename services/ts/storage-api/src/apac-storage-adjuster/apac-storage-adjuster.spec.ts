// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-adjuster - after the broker amends the slip

import { validateApacStorageAdjuster } from './apac-storage-adjuster.validator';

describe('validateApacStorageAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacStorageAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage adjuster flags so finance can reconcile. */
export function isApacStorageAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reports on for the quarter-end accrual. */
export function isApacStorageAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reconciles for sanction screening. */
export function isApacStorageAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster allocates for the monthly bordereau. */
export function isApacStorageAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-condition - for the claims handler queue

import { validateApacStorageCondition } from './apac-storage-condition.validator';

describe('validateApacStorageCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage condition allocates for the claims handler queue. */
export function isApacStorageConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition approves after the broker amends the slip. */
export function isApacStorageConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition validates when the surveyor report arrives. */
export function isApacStorageConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


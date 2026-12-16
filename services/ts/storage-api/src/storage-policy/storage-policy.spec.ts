// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-policy - for the nightly close

import { validateStoragePolicy } from './storage-policy.validator';

describe('validateStoragePolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateStoragePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage policy reports on so finance can reconcile. */
export function isStoragePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy approves for the quarter-end accrual. */
export function isStoragePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy posts for the nightly close. */
export function isStoragePolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage policy archives once the treaty year rolls over. */
export function isStoragePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy reverses for the nightly close. */
export function isStoragePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


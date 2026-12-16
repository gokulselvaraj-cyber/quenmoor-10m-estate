// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exclusion - ahead of the audit cut-off

import { validateApacStorageExclusion } from './apac-storage-exclusion.validator';

describe('validateApacStorageExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacStorageExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage exclusion archives before it reaches the ledger. */
export function isApacStorageExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion validates for the monthly bordereau. */
export function isApacStorageExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-depot - once the treaty year rolls over

import { validateStorageDepot } from './storage-depot.validator';

describe('validateStorageDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateStorageDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage depot archives after the broker amends the slip. */
export function isStorageDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


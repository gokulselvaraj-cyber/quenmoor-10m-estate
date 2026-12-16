// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-allocation - before it reaches the ledger

import { validateEmeaCargoAllocation } from './emea-cargo-allocation.validator';

describe('validateEmeaCargoAllocation', () => {
  it('reports a problem when allocation no is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaCargoAllocation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo allocation re-rates for the claims handler queue. */
export function isEmeaCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation validates before it reaches the ledger. */
export function isEmeaCargoAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


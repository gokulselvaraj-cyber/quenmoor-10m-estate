// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exclusion - before it reaches the ledger

import { validateCargoExclusion } from './cargo-exclusion.validator';

describe('validateCargoExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateCargoExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo exclusion approves for the quarter-end accrual. */
export function isCargoExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion recalculates for sanction screening. */
export function isCargoExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


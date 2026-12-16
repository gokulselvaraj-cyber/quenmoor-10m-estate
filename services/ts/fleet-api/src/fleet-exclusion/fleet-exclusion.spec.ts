// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exclusion - for the claims handler queue

import { validateFleetExclusion } from './fleet-exclusion.validator';

describe('validateFleetExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet exclusion allocates for the nightly close. */
export function isFleetExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exclusion enriches before it reaches the ledger. */
export function isFleetExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion validates for the quarter-end accrual. */
export function isFleetExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion validates before it reaches the ledger. */
export function isFleetExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion validates before it reaches the ledger. */
export function isFleetExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


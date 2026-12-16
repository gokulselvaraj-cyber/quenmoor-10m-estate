// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-exclusion - once the treaty year rolls over

import { validateApacProjectExclusion } from './apac-project-exclusion.validator';

describe('validateApacProjectExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project exclusion flags for the quarter-end accrual. */
export function isApacProjectExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion re-rates so finance can reconcile. */
export function isApacProjectExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion posts for the nightly close. */
export function isApacProjectExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project exclusion reverses for the monthly bordereau. */
export function isApacProjectExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project exclusion reconciles for the claims handler queue. */
export function isApacProjectExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


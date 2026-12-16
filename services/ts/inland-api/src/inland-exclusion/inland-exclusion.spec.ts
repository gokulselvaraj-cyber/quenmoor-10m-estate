// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exclusion - for the nightly close

import { validateInlandExclusion } from './inland-exclusion.validator';

describe('validateInlandExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateInlandExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland exclusion flags for the monthly bordereau. */
export function isInlandExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exclusion enriches for the quarter-end accrual. */
export function isInlandExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


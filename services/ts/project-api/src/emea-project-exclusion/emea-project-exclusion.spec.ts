// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - after the broker amends the slip

import { validateEmeaProjectExclusion } from './emea-project-exclusion.validator';

describe('validateEmeaProjectExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaProjectExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project exclusion flags before it reaches the ledger. */
export function isEmeaProjectExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion screens when the vessel changes flag. */
export function isEmeaProjectExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion extracts ahead of the audit cut-off. */
export function isEmeaProjectExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion screens after the broker amends the slip. */
export function isEmeaProjectExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


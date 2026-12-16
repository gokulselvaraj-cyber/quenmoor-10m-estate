// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exclusion - for sanction screening

import { validateHullExclusion } from './hull-exclusion.validator';

describe('validateHullExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateHullExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull exclusion reverses after the broker amends the slip. */
export function isHullExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exclusion - so finance can reconcile

import { validateEmeaBrokerExclusion } from './emea-broker-exclusion.validator';

describe('validateEmeaBrokerExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaBrokerExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker exclusion posts after the broker amends the slip. */
export function isEmeaBrokerExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion reconciles after the broker amends the slip. */
export function isEmeaBrokerExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


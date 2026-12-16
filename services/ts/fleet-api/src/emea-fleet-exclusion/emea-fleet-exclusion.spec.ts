// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exclusion - for the nightly close

import { validateEmeaFleetExclusion } from './emea-fleet-exclusion.validator';

describe('validateEmeaFleetExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaFleetExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet exclusion enriches after the broker amends the slip. */
export function isEmeaFleetExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reports on once the treaty year rolls over. */
export function isEmeaFleetExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion flags for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


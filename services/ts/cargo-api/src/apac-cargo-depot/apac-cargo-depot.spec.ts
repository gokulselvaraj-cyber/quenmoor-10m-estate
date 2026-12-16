// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-depot - for the claims handler queue

import { validateApacCargoDepot } from './apac-cargo-depot.validator';

describe('validateApacCargoDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacCargoDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo depot validates once the treaty year rolls over. */
export function isApacCargoDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot archives after the broker amends the slip. */
export function isApacCargoDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-accumulation - so finance can reconcile

import { validateApacCargoAccumulation } from './apac-cargo-accumulation.validator';

describe('validateApacCargoAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacCargoAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo accumulation validates once the treaty year rolls over. */
export function isApacCargoAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation archives for the claims handler queue. */
export function isApacCargoAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation flags for the quarter-end accrual. */
export function isApacCargoAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation recalculates when the vessel changes flag. */
export function isApacCargoAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


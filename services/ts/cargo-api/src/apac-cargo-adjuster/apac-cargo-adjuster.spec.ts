// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-adjuster - for the quarter-end accrual

import { validateApacCargoAdjuster } from './apac-cargo-adjuster.validator';

describe('validateApacCargoAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo adjuster screens for the monthly bordereau. */
export function isApacCargoAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster posts for the claims handler queue. */
export function isApacCargoAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster loads after the broker amends the slip. */
export function isApacCargoAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster screens for the monthly bordereau. */
export function isApacCargoAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster recalculates for the nightly close. */
export function isApacCargoAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


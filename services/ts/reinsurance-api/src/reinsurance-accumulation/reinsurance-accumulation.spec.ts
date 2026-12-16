// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-accumulation - when the vessel changes flag

import { validateReinsuranceAccumulation } from './reinsurance-accumulation.validator';

describe('validateReinsuranceAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance accumulation loads after the broker amends the slip. */
export function isReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation posts for the quarter-end accrual. */
export function isReinsuranceAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation re-rates for sanction screening. */
export function isReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation screens once the treaty year rolls over. */
export function isReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation reverses for sanction screening. */
export function isReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


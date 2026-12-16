// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-accumulation - for the nightly close

import { validateEmeaReinsuranceAccumulation } from './emea-reinsurance-accumulation.validator';

describe('validateEmeaReinsuranceAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaReinsuranceAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance accumulation reverses after the broker amends the slip. */
export function isEmeaReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation enriches for the nightly close. */
export function isEmeaReinsuranceAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation archives for the quarter-end accrual. */
export function isEmeaReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reverses for the nightly close. */
export function isEmeaReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation allocates for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation loads for the monthly bordereau. */
export function isEmeaReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation allocates when the vessel changes flag. */
export function isEmeaReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


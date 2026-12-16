// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exposure - for the claims handler queue

import { validateEmeaInlandExposure } from './emea-inland-exposure.validator';

describe('validateEmeaInlandExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaInlandExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland exposure archives for the monthly bordereau. */
export function isEmeaInlandExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure enriches for the claims handler queue. */
export function isEmeaInlandExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure allocates when the surveyor report arrives. */
export function isEmeaInlandExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure re-rates for the quarter-end accrual. */
export function isEmeaInlandExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure reverses before it reaches the ledger. */
export function isEmeaInlandExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


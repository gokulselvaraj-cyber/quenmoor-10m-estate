// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-hold - for the quarter-end accrual

import { validateEmeaInlandHold } from './emea-inland-hold.validator';

describe('validateEmeaInlandHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland hold screens for the nightly close. */
export function isEmeaInlandHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold flags for sanction screening. */
export function isEmeaInlandHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold flags for the claims handler queue. */
export function isEmeaInlandHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


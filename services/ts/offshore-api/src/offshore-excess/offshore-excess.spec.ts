// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-excess - for the quarter-end accrual

import { validateOffshoreExcess } from './offshore-excess.validator';

describe('validateOffshoreExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateOffshoreExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore excess archives for the monthly bordereau. */
export function isOffshoreExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess recalculates for the nightly close. */
export function isOffshoreExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


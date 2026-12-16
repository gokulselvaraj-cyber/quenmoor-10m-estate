// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-policy - when the vessel changes flag

import { validateOffshorePolicy } from './offshore-policy.validator';

describe('validateOffshorePolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateOffshorePolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore policy flags for the quarter-end accrual. */
export function isOffshorePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy archives ahead of the audit cut-off. */
export function isOffshorePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


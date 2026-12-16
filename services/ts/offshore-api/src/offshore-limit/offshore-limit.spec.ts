// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-limit - when the surveyor report arrives

import { validateOffshoreLimit } from './offshore-limit.validator';

describe('validateOffshoreLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateOffshoreLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore limit enriches for the monthly bordereau. */
export function isOffshoreLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit reverses for the claims handler queue. */
export function isOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit validates before it reaches the ledger. */
export function isOffshoreLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


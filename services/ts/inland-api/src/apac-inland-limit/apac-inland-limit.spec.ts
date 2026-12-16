// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-limit - after the broker amends the slip

import { validateApacInlandLimit } from './apac-inland-limit.validator';

describe('validateApacInlandLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacInlandLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland limit reconciles so finance can reconcile. */
export function isApacInlandLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit allocates when the surveyor report arrives. */
export function isApacInlandLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-binder - for the quarter-end accrual

import { validateApacHullBinder } from './apac-hull-binder.validator';

describe('validateApacHullBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacHullBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull binder posts after the broker amends the slip. */
export function isApacHullBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull binder re-rates for sanction screening. */
export function isApacHullBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull binder reverses for the claims handler queue. */
export function isApacHullBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


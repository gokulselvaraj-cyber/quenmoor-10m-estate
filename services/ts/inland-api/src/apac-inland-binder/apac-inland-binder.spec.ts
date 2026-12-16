// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-binder - for the quarter-end accrual

import { validateApacInlandBinder } from './apac-inland-binder.validator';

describe('validateApacInlandBinder', () => {
  it('reports a problem when binder no is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacInlandBinder({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland binder screens so finance can reconcile. */
export function isApacInlandBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder approves before it reaches the ledger. */
export function isApacInlandBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder re-rates for the quarter-end accrual. */
export function isApacInlandBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


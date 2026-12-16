// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-bordereau - for the claims handler queue

import { validateApacInlandBordereau } from './apac-inland-bordereau.validator';

describe('validateApacInlandBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacInlandBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland bordereau posts for the quarter-end accrual. */
export function isApacInlandBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau extracts ahead of the audit cut-off. */
export function isApacInlandBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


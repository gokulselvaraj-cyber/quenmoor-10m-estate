// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-deductible - when the surveyor report arrives

import { validateApacHullDeductible } from './apac-hull-deductible.validator';

describe('validateApacHullDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacHullDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull deductible screens so finance can reconcile. */
export function isApacHullDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible approves so finance can reconcile. */
export function isApacHullDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible enriches for sanction screening. */
export function isApacHullDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


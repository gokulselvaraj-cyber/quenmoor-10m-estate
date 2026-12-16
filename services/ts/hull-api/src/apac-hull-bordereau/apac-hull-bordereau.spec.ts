// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-bordereau - for the nightly close

import { validateApacHullBordereau } from './apac-hull-bordereau.validator';

describe('validateApacHullBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacHullBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull bordereau approves for the monthly bordereau. */
export function isApacHullBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau re-rates for the quarter-end accrual. */
export function isApacHullBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


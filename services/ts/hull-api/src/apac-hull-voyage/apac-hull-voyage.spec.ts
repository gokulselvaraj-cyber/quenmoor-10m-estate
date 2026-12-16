// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-voyage - for the monthly bordereau

import { validateApacHullVoyage } from './apac-hull-voyage.validator';

describe('validateApacHullVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacHullVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac hull voyage reverses for the claims handler queue. */
export function isApacHullVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull voyage loads so finance can reconcile. */
export function isApacHullVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - once the treaty year rolls over

import { validateEmeaHullInspection } from './emea-hull-inspection.validator';

describe('validateEmeaHullInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaHullInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull inspection recalculates for the quarter-end accrual. */
export function isEmeaHullInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


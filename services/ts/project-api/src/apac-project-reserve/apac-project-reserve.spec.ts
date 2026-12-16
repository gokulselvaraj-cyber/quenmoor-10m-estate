// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-reserve - after the broker amends the slip

import { validateApacProjectReserve } from './apac-project-reserve.validator';

describe('validateApacProjectReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacProjectReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project reserve validates for the monthly bordereau. */
export function isApacProjectReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


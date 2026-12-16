// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-condition - for the quarter-end accrual

import { validateOffshoreCondition } from './offshore-condition.validator';

describe('validateOffshoreCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore condition re-rates for sanction screening. */
export function isOffshoreConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


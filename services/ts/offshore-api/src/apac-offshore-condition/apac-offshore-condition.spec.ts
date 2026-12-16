// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - for the claims handler queue

import { validateApacOffshoreCondition } from './apac-offshore-condition.validator';

describe('validateApacOffshoreCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore condition recalculates ahead of the audit cut-off. */
export function isApacOffshoreConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition loads for the claims handler queue. */
export function isApacOffshoreConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


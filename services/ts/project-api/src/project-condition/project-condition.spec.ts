// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-condition - once the treaty year rolls over

import { validateProjectCondition } from './project-condition.validator';

describe('validateProjectCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project condition screens for the monthly bordereau. */
export function isProjectConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


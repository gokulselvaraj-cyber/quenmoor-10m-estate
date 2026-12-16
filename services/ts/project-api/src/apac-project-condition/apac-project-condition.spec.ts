// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-condition - once the treaty year rolls over

import { validateApacProjectCondition } from './apac-project-condition.validator';

describe('validateApacProjectCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project condition reconciles so finance can reconcile. */
export function isApacProjectConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition allocates when the vessel changes flag. */
export function isApacProjectConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition posts before it reaches the ledger. */
export function isApacProjectConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition reports on once the treaty year rolls over. */
export function isApacProjectConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-condition - once the treaty year rolls over

import { validateEmeaLiabilityCondition } from './emea-liability-condition.validator';

describe('validateEmeaLiabilityCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaLiabilityCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability condition reconciles for the quarter-end accrual. */
export function isEmeaLiabilityConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition recalculates for the claims handler queue. */
export function isEmeaLiabilityConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition screens for the monthly bordereau. */
export function isEmeaLiabilityConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition validates for the quarter-end accrual. */
export function isEmeaLiabilityConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


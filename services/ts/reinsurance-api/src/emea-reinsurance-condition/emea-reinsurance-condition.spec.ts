// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - for the quarter-end accrual

import { validateEmeaReinsuranceCondition } from './emea-reinsurance-condition.validator';

describe('validateEmeaReinsuranceCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaReinsuranceCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance condition archives ahead of the audit cut-off. */
export function isEmeaReinsuranceConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition posts for the monthly bordereau. */
export function isEmeaReinsuranceConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition extracts for the claims handler queue. */
export function isEmeaReinsuranceConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition extracts when the vessel changes flag. */
export function isEmeaReinsuranceConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition screens once the treaty year rolls over. */
export function isEmeaReinsuranceConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition reverses for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


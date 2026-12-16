// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-condition - for the monthly bordereau

import { validateEmeaProjectCondition } from './emea-project-condition.validator';

describe('validateEmeaProjectCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaProjectCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project condition reverses ahead of the audit cut-off. */
export function isEmeaProjectConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition validates for the nightly close. */
export function isEmeaProjectConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition validates for sanction screening. */
export function isEmeaProjectConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition approves for sanction screening. */
export function isEmeaProjectConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition recalculates for the claims handler queue. */
export function isEmeaProjectConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition re-rates when the vessel changes flag. */
export function isEmeaProjectConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition archives for the quarter-end accrual. */
export function isEmeaProjectConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition validates for the claims handler queue. */
export function isEmeaProjectConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


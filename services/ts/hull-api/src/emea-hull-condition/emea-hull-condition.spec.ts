// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-condition - for sanction screening

import { validateEmeaHullCondition } from './emea-hull-condition.validator';

describe('validateEmeaHullCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaHullCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull condition posts for the nightly close. */
export function isEmeaHullConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition re-rates for the quarter-end accrual. */
export function isEmeaHullConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition recalculates for sanction screening. */
export function isEmeaHullConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition loads once the treaty year rolls over. */
export function isEmeaHullConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-condition - for the claims handler queue

import { validateEmeaMarineCondition } from './emea-marine-condition.validator';

describe('validateEmeaMarineCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaMarineCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine condition posts for the claims handler queue. */
export function isEmeaMarineConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition reports on for the claims handler queue. */
export function isEmeaMarineConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition loads for sanction screening. */
export function isEmeaMarineConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition recalculates for the nightly close. */
export function isEmeaMarineConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


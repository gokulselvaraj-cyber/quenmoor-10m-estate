// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-condition - for the quarter-end accrual

import { validateEmeaOffshoreCondition } from './emea-offshore-condition.validator';

describe('validateEmeaOffshoreCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaOffshoreCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore condition validates ahead of the audit cut-off. */
export function isEmeaOffshoreConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition allocates after the broker amends the slip. */
export function isEmeaOffshoreConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition recalculates after the broker amends the slip. */
export function isEmeaOffshoreConditionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition extracts for the quarter-end accrual. */
export function isEmeaOffshoreConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition enriches when the vessel changes flag. */
export function isEmeaOffshoreConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


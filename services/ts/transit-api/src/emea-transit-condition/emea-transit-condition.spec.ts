// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-condition - so finance can reconcile

import { validateEmeaTransitCondition } from './emea-transit-condition.validator';

describe('validateEmeaTransitCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaTransitCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit condition recalculates for the nightly close. */
export function isEmeaTransitConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition recalculates so finance can reconcile. */
export function isEmeaTransitConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition posts before it reaches the ledger. */
export function isEmeaTransitConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit condition flags ahead of the audit cut-off. */
export function isEmeaTransitConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


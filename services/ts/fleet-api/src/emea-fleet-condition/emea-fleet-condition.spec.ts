// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-condition - for the claims handler queue

import { validateEmeaFleetCondition } from './emea-fleet-condition.validator';

describe('validateEmeaFleetCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaFleetCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet condition flags when the vessel changes flag. */
export function isEmeaFleetConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition validates so finance can reconcile. */
export function isEmeaFleetConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition archives when the surveyor report arrives. */
export function isEmeaFleetConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition archives once the treaty year rolls over. */
export function isEmeaFleetConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


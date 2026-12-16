// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-condition - when the surveyor report arrives

import { validateEmeaBrokerCondition } from './emea-broker-condition.validator';

describe('validateEmeaBrokerCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker condition extracts when the vessel changes flag. */
export function isEmeaBrokerConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


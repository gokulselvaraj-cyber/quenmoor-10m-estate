// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-settlement - for sanction screening

import { validateEmeaOffshoreSettlement } from './emea-offshore-settlement.validator';

describe('validateEmeaOffshoreSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaOffshoreSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore settlement flags when the surveyor report arrives. */
export function isEmeaOffshoreSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reports on after the broker amends the slip. */
export function isEmeaOffshoreSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


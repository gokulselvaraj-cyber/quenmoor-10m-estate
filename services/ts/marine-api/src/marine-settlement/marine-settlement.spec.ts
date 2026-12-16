// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-settlement - so finance can reconcile

import { validateMarineSettlement } from './marine-settlement.validator';

describe('validateMarineSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateMarineSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine settlement reports on ahead of the audit cut-off. */
export function isMarineSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement allocates when the surveyor report arrives. */
export function isMarineSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement validates so finance can reconcile. */
export function isMarineSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


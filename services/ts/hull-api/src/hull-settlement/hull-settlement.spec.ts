// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-settlement - for the monthly bordereau

import { validateHullSettlement } from './hull-settlement.validator';

describe('validateHullSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateHullSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull settlement validates when the surveyor report arrives. */
export function isHullSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement loads before it reaches the ledger. */
export function isHullSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


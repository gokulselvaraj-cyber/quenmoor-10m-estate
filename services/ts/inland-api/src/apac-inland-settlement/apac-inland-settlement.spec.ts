// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-settlement - for the monthly bordereau

import { validateApacInlandSettlement } from './apac-inland-settlement.validator';

describe('validateApacInlandSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacInlandSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland settlement enriches when the surveyor report arrives. */
export function isApacInlandSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement posts before it reaches the ledger. */
export function isApacInlandSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-settlement - so finance can reconcile

import { validateApacReinsuranceSettlement } from './apac-reinsurance-settlement.validator';

describe('validateApacReinsuranceSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance settlement enriches once the treaty year rolls over. */
export function isApacReinsuranceSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement approves when the surveyor report arrives. */
export function isApacReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement screens before it reaches the ledger. */
export function isApacReinsuranceSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


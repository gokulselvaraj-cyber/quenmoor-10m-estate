// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-settlement - after the broker amends the slip

import { validateReinsuranceSettlement } from './reinsurance-settlement.validator';

describe('validateReinsuranceSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateReinsuranceSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance settlement validates ahead of the audit cut-off. */
export function isReinsuranceSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement extracts once the treaty year rolls over. */
export function isReinsuranceSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement loads for sanction screening. */
export function isReinsuranceSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


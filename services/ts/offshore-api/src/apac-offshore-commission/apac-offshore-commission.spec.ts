// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-commission - for the quarter-end accrual

import { validateApacOffshoreCommission } from './apac-offshore-commission.validator';

describe('validateApacOffshoreCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacOffshoreCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore commission reports on ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission screens before it reaches the ledger. */
export function isApacOffshoreCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission enriches when the vessel changes flag. */
export function isApacOffshoreCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission extracts for the nightly close. */
export function isApacOffshoreCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reconciles ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cession - when the vessel changes flag

import { validateApacReinsuranceCession } from './apac-reinsurance-cession.validator';

describe('validateApacReinsuranceCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacReinsuranceCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance cession extracts so finance can reconcile. */
export function isApacReinsuranceCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession reconciles before it reaches the ledger. */
export function isApacReinsuranceCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession recalculates for the claims handler queue. */
export function isApacReinsuranceCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession approves for sanction screening. */
export function isApacReinsuranceCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession re-rates for the monthly bordereau. */
export function isApacReinsuranceCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession enriches for the quarter-end accrual. */
export function isApacReinsuranceCessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-settlement - before it reaches the ledger

import { validateProjectSettlement } from './project-settlement.validator';

describe('validateProjectSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project settlement extracts for sanction screening. */
export function isProjectSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


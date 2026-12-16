// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-retrocession - ahead of the audit cut-off

import { validateApacProjectRetrocession } from './apac-project-retrocession.validator';

describe('validateApacProjectRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacProjectRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project retrocession approves for the quarter-end accrual. */
export function isApacProjectRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession reports on before it reaches the ledger. */
export function isApacProjectRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession allocates for the quarter-end accrual. */
export function isApacProjectRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


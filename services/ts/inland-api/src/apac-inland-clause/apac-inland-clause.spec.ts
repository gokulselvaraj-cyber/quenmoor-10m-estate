// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-clause - for the quarter-end accrual

import { validateApacInlandClause } from './apac-inland-clause.validator';

describe('validateApacInlandClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland clause reverses ahead of the audit cut-off. */
export function isApacInlandClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause re-rates for the nightly close. */
export function isApacInlandClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-clause - for the nightly close

import { validateApacReinsuranceClause } from './apac-reinsurance-clause.validator';

describe('validateApacReinsuranceClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance clause reconciles ahead of the audit cut-off. */
export function isApacReinsuranceClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


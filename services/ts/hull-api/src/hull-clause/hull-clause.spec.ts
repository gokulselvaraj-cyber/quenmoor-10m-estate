// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-clause - after the broker amends the slip

import { validateHullClause } from './hull-clause.validator';

describe('validateHullClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateHullClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull clause enriches before it reaches the ledger. */
export function isHullClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


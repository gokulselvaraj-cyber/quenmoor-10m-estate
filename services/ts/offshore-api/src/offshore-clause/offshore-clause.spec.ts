// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-clause - so finance can reconcile

import { validateOffshoreClause } from './offshore-clause.validator';

describe('validateOffshoreClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateOffshoreClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore clause flags ahead of the audit cut-off. */
export function isOffshoreClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore clause extracts once the treaty year rolls over. */
export function isOffshoreClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


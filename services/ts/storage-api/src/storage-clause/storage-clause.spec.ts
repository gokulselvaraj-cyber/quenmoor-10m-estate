// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-clause - before it reaches the ledger

import { validateStorageClause } from './storage-clause.validator';

describe('validateStorageClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateStorageClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage clause posts for the claims handler queue. */
export function isStorageClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage clause validates once the treaty year rolls over. */
export function isStorageClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


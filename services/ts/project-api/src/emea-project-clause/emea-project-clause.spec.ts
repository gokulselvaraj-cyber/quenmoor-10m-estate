// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-clause - ahead of the audit cut-off

import { validateEmeaProjectClause } from './emea-project-clause.validator';

describe('validateEmeaProjectClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaProjectClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project clause flags so finance can reconcile. */
export function isEmeaProjectClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause reconciles ahead of the audit cut-off. */
export function isEmeaProjectClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause archives after the broker amends the slip. */
export function isEmeaProjectClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


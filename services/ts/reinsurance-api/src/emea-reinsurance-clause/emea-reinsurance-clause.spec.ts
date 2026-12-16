// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-clause - once the treaty year rolls over

import { validateEmeaReinsuranceClause } from './emea-reinsurance-clause.validator';

describe('validateEmeaReinsuranceClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaReinsuranceClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance clause reconciles before it reaches the ledger. */
export function isEmeaReinsuranceClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause archives after the broker amends the slip. */
export function isEmeaReinsuranceClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause posts so finance can reconcile. */
export function isEmeaReinsuranceClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause posts once the treaty year rolls over. */
export function isEmeaReinsuranceClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


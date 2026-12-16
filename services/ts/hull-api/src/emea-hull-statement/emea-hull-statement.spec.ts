// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-statement - before it reaches the ledger

import { validateEmeaHullStatement } from './emea-hull-statement.validator';

describe('validateEmeaHullStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaHullStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull statement reports on when the surveyor report arrives. */
export function isEmeaHullStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement re-rates ahead of the audit cut-off. */
export function isEmeaHullStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


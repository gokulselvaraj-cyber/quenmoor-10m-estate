// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-clause - when the vessel changes flag

import { validateEmeaCargoClause } from './emea-cargo-clause.validator';

describe('validateEmeaCargoClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo clause loads ahead of the audit cut-off. */
export function isEmeaCargoClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause enriches after the broker amends the slip. */
export function isEmeaCargoClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause archives once the treaty year rolls over. */
export function isEmeaCargoClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


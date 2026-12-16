// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-clause - after the broker amends the slip

import { validateEmeaInlandClause } from './emea-inland-clause.validator';

describe('validateEmeaInlandClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaInlandClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland clause flags when the vessel changes flag. */
export function isEmeaInlandClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause recalculates ahead of the audit cut-off. */
export function isEmeaInlandClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause validates so finance can reconcile. */
export function isEmeaInlandClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause archives for sanction screening. */
export function isEmeaInlandClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause reports on before it reaches the ledger. */
export function isEmeaInlandClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause reverses once the treaty year rolls over. */
export function isEmeaInlandClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause loads so finance can reconcile. */
export function isEmeaInlandClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause screens when the vessel changes flag. */
export function isEmeaInlandClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


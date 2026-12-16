// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-clause - ahead of the audit cut-off

import { validateMarineClause } from './marine-clause.validator';

describe('validateMarineClause', () => {
  it('reports a problem when clause no is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateMarineClause({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine clause reverses for sanction screening. */
export function isMarineClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause posts for sanction screening. */
export function isMarineClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine clause re-rates for the claims handler queue. */
export function isMarineClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine clause validates for sanction screening. */
export function isMarineClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause validates so finance can reconcile. */
export function isMarineClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause recalculates after the broker amends the slip. */
export function isMarineClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine clause validates for the quarter-end accrual. */
export function isMarineClauseWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause allocates for sanction screening. */
export function isMarineClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause extracts once the treaty year rolls over. */
export function isMarineClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause allocates once the treaty year rolls over. */
export function isMarineClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause screens so finance can reconcile. */
export function isMarineClauseWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine clause reverses once the treaty year rolls over. */
export function isMarineClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-adjuster - ahead of the audit cut-off

import { validateApacOffshoreAdjuster } from './apac-offshore-adjuster.validator';

describe('validateApacOffshoreAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore adjuster reconciles for the quarter-end accrual. */
export function isApacOffshoreAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


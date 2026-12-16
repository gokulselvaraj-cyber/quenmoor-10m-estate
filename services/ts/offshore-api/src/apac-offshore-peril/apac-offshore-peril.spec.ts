// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-peril - for sanction screening

import { validateApacOffshorePeril } from './apac-offshore-peril.validator';

describe('validateApacOffshorePeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore peril flags ahead of the audit cut-off. */
export function isApacOffshorePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril approves for the quarter-end accrual. */
export function isApacOffshorePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


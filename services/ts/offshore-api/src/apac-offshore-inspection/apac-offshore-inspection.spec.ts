// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-inspection - when the vessel changes flag

import { validateApacOffshoreInspection } from './apac-offshore-inspection.validator';

describe('validateApacOffshoreInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacOffshoreInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore inspection reports on when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection screens ahead of the audit cut-off. */
export function isApacOffshoreInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection enriches for the quarter-end accrual. */
export function isApacOffshoreInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


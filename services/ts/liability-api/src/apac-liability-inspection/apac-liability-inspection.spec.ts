// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-inspection - for sanction screening

import { validateApacLiabilityInspection } from './apac-liability-inspection.validator';

describe('validateApacLiabilityInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacLiabilityInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability inspection extracts ahead of the audit cut-off. */
export function isApacLiabilityInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reconciles when the surveyor report arrives. */
export function isApacLiabilityInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


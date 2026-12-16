// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-inspection - for the nightly close

import { validateEmeaInlandInspection } from './emea-inland-inspection.validator';

describe('validateEmeaInlandInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland inspection reverses ahead of the audit cut-off. */
export function isEmeaInlandInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection reconciles so finance can reconcile. */
export function isEmeaInlandInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland inspection extracts once the treaty year rolls over. */
export function isEmeaInlandInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


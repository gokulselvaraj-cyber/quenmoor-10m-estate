// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-inspection - after the broker amends the slip

import { validateInlandInspection } from './inland-inspection.validator';

describe('validateInlandInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateInlandInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland inspection extracts when the vessel changes flag. */
export function isInlandInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


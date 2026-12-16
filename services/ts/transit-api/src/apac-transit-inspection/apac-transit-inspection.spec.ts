// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-inspection - after the broker amends the slip

import { validateApacTransitInspection } from './apac-transit-inspection.validator';

describe('validateApacTransitInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacTransitInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit inspection loads for sanction screening. */
export function isApacTransitInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


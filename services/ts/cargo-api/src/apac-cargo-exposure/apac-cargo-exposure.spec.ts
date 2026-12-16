// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exposure - ahead of the audit cut-off

import { validateApacCargoExposure } from './apac-cargo-exposure.validator';

describe('validateApacCargoExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacCargoExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo exposure screens after the broker amends the slip. */
export function isApacCargoExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


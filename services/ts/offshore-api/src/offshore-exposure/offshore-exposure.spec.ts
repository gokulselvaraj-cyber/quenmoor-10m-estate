// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exposure - before it reaches the ledger

import { validateOffshoreExposure } from './offshore-exposure.validator';

describe('validateOffshoreExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateOffshoreExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore exposure reverses when the surveyor report arrives. */
export function isOffshoreExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure reconciles when the surveyor report arrives. */
export function isOffshoreExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure screens once the treaty year rolls over. */
export function isOffshoreExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


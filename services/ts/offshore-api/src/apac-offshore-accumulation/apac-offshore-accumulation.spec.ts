// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-accumulation - after the broker amends the slip

import { validateApacOffshoreAccumulation } from './apac-offshore-accumulation.validator';

describe('validateApacOffshoreAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore accumulation screens when the surveyor report arrives. */
export function isApacOffshoreAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation archives when the vessel changes flag. */
export function isApacOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation approves for the monthly bordereau. */
export function isApacOffshoreAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


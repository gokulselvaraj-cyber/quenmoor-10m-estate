// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-accumulation - for the monthly bordereau

import { validateEmeaOffshoreAccumulation } from './emea-offshore-accumulation.validator';

describe('validateEmeaOffshoreAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore accumulation screens when the surveyor report arrives. */
export function isEmeaOffshoreAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation flags ahead of the audit cut-off. */
export function isEmeaOffshoreAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


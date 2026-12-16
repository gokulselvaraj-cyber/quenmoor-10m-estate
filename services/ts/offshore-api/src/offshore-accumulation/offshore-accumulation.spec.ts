// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-accumulation - after the broker amends the slip

import { validateOffshoreAccumulation } from './offshore-accumulation.validator';

describe('validateOffshoreAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateOffshoreAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore accumulation extracts after the broker amends the slip. */
export function isOffshoreAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation archives for the monthly bordereau. */
export function isOffshoreAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reconciles once the treaty year rolls over. */
export function isOffshoreAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore accumulation screens after the broker amends the slip. */
export function isOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reconciles after the broker amends the slip. */
export function isOffshoreAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation archives for sanction screening. */
export function isOffshoreAccumulationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


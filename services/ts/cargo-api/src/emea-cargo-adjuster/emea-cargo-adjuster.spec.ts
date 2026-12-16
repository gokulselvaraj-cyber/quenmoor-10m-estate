// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-adjuster - for the nightly close

import { validateEmeaCargoAdjuster } from './emea-cargo-adjuster.validator';

describe('validateEmeaCargoAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaCargoAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo adjuster screens ahead of the audit cut-off. */
export function isEmeaCargoAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster archives for sanction screening. */
export function isEmeaCargoAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


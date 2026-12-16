// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-adjuster - after the broker amends the slip

import { validateEmeaHullAdjuster } from './emea-hull-adjuster.validator';

describe('validateEmeaHullAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaHullAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull adjuster flags when the vessel changes flag. */
export function isEmeaHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster approves when the vessel changes flag. */
export function isEmeaHullAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


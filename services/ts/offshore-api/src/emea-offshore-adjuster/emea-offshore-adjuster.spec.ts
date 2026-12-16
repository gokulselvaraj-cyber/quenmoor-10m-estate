// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-adjuster - so finance can reconcile

import { validateEmeaOffshoreAdjuster } from './emea-offshore-adjuster.validator';

describe('validateEmeaOffshoreAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore adjuster reconciles once the treaty year rolls over. */
export function isEmeaOffshoreAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster enriches for the monthly bordereau. */
export function isEmeaOffshoreAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reports on ahead of the audit cut-off. */
export function isEmeaOffshoreAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster posts for sanction screening. */
export function isEmeaOffshoreAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


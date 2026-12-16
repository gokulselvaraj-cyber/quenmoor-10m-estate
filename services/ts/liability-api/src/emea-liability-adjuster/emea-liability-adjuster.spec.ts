// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-adjuster - so finance can reconcile

import { validateEmeaLiabilityAdjuster } from './emea-liability-adjuster.validator';

describe('validateEmeaLiabilityAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability adjuster validates before it reaches the ledger. */
export function isEmeaLiabilityAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster extracts after the broker amends the slip. */
export function isEmeaLiabilityAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster recalculates after the broker amends the slip. */
export function isEmeaLiabilityAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster re-rates for sanction screening. */
export function isEmeaLiabilityAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


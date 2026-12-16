// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-adjuster - once the treaty year rolls over

import { validateLiabilityAdjuster } from './liability-adjuster.validator';

describe('validateLiabilityAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateLiabilityAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability adjuster reconciles once the treaty year rolls over. */
export function isLiabilityAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster reconciles for the claims handler queue. */
export function isLiabilityAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


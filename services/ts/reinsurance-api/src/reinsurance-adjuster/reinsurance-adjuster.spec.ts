// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-adjuster - after the broker amends the slip

import { validateReinsuranceAdjuster } from './reinsurance-adjuster.validator';

describe('validateReinsuranceAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateReinsuranceAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance adjuster flags once the treaty year rolls over. */
export function isReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster enriches before it reaches the ledger. */
export function isReinsuranceAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster flags for the nightly close. */
export function isReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster screens after the broker amends the slip. */
export function isReinsuranceAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster posts when the surveyor report arrives. */
export function isReinsuranceAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


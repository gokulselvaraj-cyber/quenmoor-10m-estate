// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-adjuster - for the quarter-end accrual

import { validateApacTransitAdjuster } from './apac-transit-adjuster.validator';

describe('validateApacTransitAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacTransitAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit adjuster enriches before it reaches the ledger. */
export function isApacTransitAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster flags after the broker amends the slip. */
export function isApacTransitAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster approves for the nightly close. */
export function isApacTransitAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates for the quarter-end accrual. */
export function isApacTransitAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reports on for the monthly bordereau. */
export function isApacTransitAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reverses so finance can reconcile. */
export function isApacTransitAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates for the monthly bordereau. */
export function isApacTransitAdjusterWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster screens for the quarter-end accrual. */
export function isApacTransitAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


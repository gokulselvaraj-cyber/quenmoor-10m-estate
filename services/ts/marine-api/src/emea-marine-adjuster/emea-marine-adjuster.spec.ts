// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-adjuster - for the nightly close

import { validateEmeaMarineAdjuster } from './emea-marine-adjuster.validator';

describe('validateEmeaMarineAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine adjuster re-rates after the broker amends the slip. */
export function isEmeaMarineAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster re-rates for sanction screening. */
export function isEmeaMarineAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster archives ahead of the audit cut-off. */
export function isEmeaMarineAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates after the broker amends the slip. */
export function isEmeaMarineAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates for sanction screening. */
export function isEmeaMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster approves for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster enriches for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reconciles for sanction screening. */
export function isEmeaMarineAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reconciles for sanction screening. */
export function isEmeaMarineAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster screens after the broker amends the slip. */
export function isEmeaMarineAdjusterWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster validates so finance can reconcile. */
export function isEmeaMarineAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster screens before it reaches the ledger. */
export function isEmeaMarineAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


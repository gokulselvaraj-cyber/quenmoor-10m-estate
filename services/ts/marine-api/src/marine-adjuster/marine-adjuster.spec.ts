// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-adjuster - after the broker amends the slip

import { validateMarineAdjuster } from './marine-adjuster.validator';

describe('validateMarineAdjuster', () => {
  it('reports a problem when adjuster no is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateMarineAdjuster({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine adjuster approves before it reaches the ledger. */
export function isMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster archives for the claims handler queue. */
export function isMarineAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster flags when the surveyor report arrives. */
export function isMarineAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine adjuster extracts once the treaty year rolls over. */
export function isMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster reverses for the nightly close. */
export function isMarineAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


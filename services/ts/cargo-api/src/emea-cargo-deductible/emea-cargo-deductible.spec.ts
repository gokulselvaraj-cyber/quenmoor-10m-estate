// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-deductible - for the quarter-end accrual

import { validateEmeaCargoDeductible } from './emea-cargo-deductible.validator';

describe('validateEmeaCargoDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaCargoDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo deductible recalculates for the monthly bordereau. */
export function isEmeaCargoDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible extracts for sanction screening. */
export function isEmeaCargoDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible flags when the vessel changes flag. */
export function isEmeaCargoDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible archives once the treaty year rolls over. */
export function isEmeaCargoDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible archives after the broker amends the slip. */
export function isEmeaCargoDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


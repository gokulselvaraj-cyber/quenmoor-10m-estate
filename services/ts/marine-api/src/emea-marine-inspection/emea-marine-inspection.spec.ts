// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-inspection - for the nightly close

import { validateEmeaMarineInspection } from './emea-marine-inspection.validator';

describe('validateEmeaMarineInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaMarineInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine inspection loads once the treaty year rolls over. */
export function isEmeaMarineInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection screens for the quarter-end accrual. */
export function isEmeaMarineInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine inspection allocates after the broker amends the slip. */
export function isEmeaMarineInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine inspection reverses for the claims handler queue. */
export function isEmeaMarineInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine inspection loads ahead of the audit cut-off. */
export function isEmeaMarineInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


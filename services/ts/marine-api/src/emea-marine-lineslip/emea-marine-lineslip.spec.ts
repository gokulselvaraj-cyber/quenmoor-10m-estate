// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - when the surveyor report arrives

import { validateEmeaMarineLineslip } from './emea-marine-lineslip.validator';

describe('validateEmeaMarineLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaMarineLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine lineslip reports on for the monthly bordereau. */
export function isEmeaMarineLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reconciles ahead of the audit cut-off. */
export function isEmeaMarineLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip flags when the surveyor report arrives. */
export function isEmeaMarineLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reverses once the treaty year rolls over. */
export function isEmeaMarineLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip recalculates after the broker amends the slip. */
export function isEmeaMarineLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip approves for the nightly close. */
export function isEmeaMarineLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reverses for the nightly close. */
export function isEmeaMarineLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


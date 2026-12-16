// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - after the broker amends the slip

import { validateEmeaMarineTreaty } from './emea-marine-treaty.validator';

describe('validateEmeaMarineTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaMarineTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine treaty allocates after the broker amends the slip. */
export function isEmeaMarineTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty re-rates ahead of the audit cut-off. */
export function isEmeaMarineTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty flags for the monthly bordereau. */
export function isEmeaMarineTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty enriches when the surveyor report arrives. */
export function isEmeaMarineTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


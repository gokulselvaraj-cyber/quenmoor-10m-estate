// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cession - once the treaty year rolls over

import { validateEmeaMarineCession } from './emea-marine-cession.validator';

describe('validateEmeaMarineCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaMarineCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine cession archives after the broker amends the slip. */
export function isEmeaMarineCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession allocates for sanction screening. */
export function isEmeaMarineCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession screens so finance can reconcile. */
export function isEmeaMarineCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


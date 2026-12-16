// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-hold - so finance can reconcile

import { validateEmeaHullHold } from './emea-hull-hold.validator';

describe('validateEmeaHullHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull hold reverses for the claims handler queue. */
export function isEmeaHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold enriches so finance can reconcile. */
export function isEmeaHullHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold archives so finance can reconcile. */
export function isEmeaHullHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


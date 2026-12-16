// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - when the surveyor report arrives

import { validateEmeaHullPeril } from './emea-hull-peril.validator';

describe('validateEmeaHullPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaHullPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull peril loads once the treaty year rolls over. */
export function isEmeaHullPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril screens for sanction screening. */
export function isEmeaHullPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril allocates so finance can reconcile. */
export function isEmeaHullPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril extracts ahead of the audit cut-off. */
export function isEmeaHullPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


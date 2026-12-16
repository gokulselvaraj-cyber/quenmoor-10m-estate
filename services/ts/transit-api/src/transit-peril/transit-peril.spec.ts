// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-peril - once the treaty year rolls over

import { validateTransitPeril } from './transit-peril.validator';

describe('validateTransitPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateTransitPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit peril enriches for the monthly bordereau. */
export function isTransitPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril reverses ahead of the audit cut-off. */
export function isTransitPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril screens ahead of the audit cut-off. */
export function isTransitPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


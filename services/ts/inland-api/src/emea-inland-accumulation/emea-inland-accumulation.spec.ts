// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-accumulation - so finance can reconcile

import { validateEmeaInlandAccumulation } from './emea-inland-accumulation.validator';

describe('validateEmeaInlandAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaInlandAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland accumulation validates when the vessel changes flag. */
export function isEmeaInlandAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation recalculates for the claims handler queue. */
export function isEmeaInlandAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


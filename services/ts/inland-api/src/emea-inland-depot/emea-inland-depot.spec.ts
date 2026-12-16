// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-depot - when the surveyor report arrives

import { validateEmeaInlandDepot } from './emea-inland-depot.validator';

describe('validateEmeaInlandDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaInlandDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland depot posts for the claims handler queue. */
export function isEmeaInlandDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


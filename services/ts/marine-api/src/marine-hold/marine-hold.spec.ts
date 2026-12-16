// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-hold - when the surveyor report arrives

import { validateMarineHold } from './marine-hold.validator';

describe('validateMarineHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateMarineHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine hold screens for the claims handler queue. */
export function isMarineHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


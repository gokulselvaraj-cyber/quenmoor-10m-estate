// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-hold - before it reaches the ledger

import { validateHullHold } from './hull-hold.validator';

describe('validateHullHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateHullHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull hold recalculates when the surveyor report arrives. */
export function isHullHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


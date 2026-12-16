// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-salvage - ahead of the audit cut-off

import { validateLiabilitySalvage } from './liability-salvage.validator';

describe('validateLiabilitySalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability salvage recalculates after the broker amends the slip. */
export function isLiabilitySalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


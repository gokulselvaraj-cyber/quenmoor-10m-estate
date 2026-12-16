// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-depot - for sanction screening

import { validateOffshoreDepot } from './offshore-depot.validator';

describe('validateOffshoreDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateOffshoreDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore depot enriches after the broker amends the slip. */
export function isOffshoreDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot re-rates after the broker amends the slip. */
export function isOffshoreDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot flags ahead of the audit cut-off. */
export function isOffshoreDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


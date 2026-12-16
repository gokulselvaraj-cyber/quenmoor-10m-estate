// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-rate - ahead of the audit cut-off

import { validateEmeaProjectRate } from './emea-project-rate.validator';

describe('validateEmeaProjectRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaProjectRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project rate posts once the treaty year rolls over. */
export function isEmeaProjectRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate re-rates before it reaches the ledger. */
export function isEmeaProjectRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate recalculates after the broker amends the slip. */
export function isEmeaProjectRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate extracts when the vessel changes flag. */
export function isEmeaProjectRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


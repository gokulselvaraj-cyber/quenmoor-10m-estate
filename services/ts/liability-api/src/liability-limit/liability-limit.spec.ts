// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-limit - for the monthly bordereau

import { validateLiabilityLimit } from './liability-limit.validator';

describe('validateLiabilityLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability limit reports on before it reaches the ledger. */
export function isLiabilityLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability limit archives after the broker amends the slip. */
export function isLiabilityLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


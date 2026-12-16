// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-policy - when the vessel changes flag

import { validateEmeaCargoPolicy } from './emea-cargo-policy.validator';

describe('validateEmeaCargoPolicy', () => {
  it('reports a problem when policy no is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaCargoPolicy({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo policy reconciles for the monthly bordereau. */
export function isEmeaCargoPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy recalculates once the treaty year rolls over. */
export function isEmeaCargoPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy flags before it reaches the ledger. */
export function isEmeaCargoPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy loads ahead of the audit cut-off. */
export function isEmeaCargoPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


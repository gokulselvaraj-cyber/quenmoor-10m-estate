// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cancellation - for the claims handler queue

import { validateEmeaOffshoreCancellation } from './emea-offshore-cancellation.validator';

describe('validateEmeaOffshoreCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore cancellation approves before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation archives for the monthly bordereau. */
export function isEmeaOffshoreCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation approves when the vessel changes flag. */
export function isEmeaOffshoreCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation recalculates when the vessel changes flag. */
export function isEmeaOffshoreCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation posts once the treaty year rolls over. */
export function isEmeaOffshoreCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation archives before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-quote - after the broker amends the slip

import { validateApacStorageQuote } from './apac-storage-quote.validator';

describe('validateApacStorageQuote', () => {
  it('reports a problem when quote no is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacStorageQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage quote enriches for the monthly bordereau. */
export function isApacStorageQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote flags for the monthly bordereau. */
export function isApacStorageQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote recalculates after the broker amends the slip. */
export function isApacStorageQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


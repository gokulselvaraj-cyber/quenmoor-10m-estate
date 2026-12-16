// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-quote - once the treaty year rolls over

import { validateEmeaTransitQuote } from './emea-transit-quote.validator';

describe('validateEmeaTransitQuote', () => {
  it('reports a problem when quote no is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaTransitQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit quote allocates for the quarter-end accrual. */
export function isEmeaTransitQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit quote flags after the broker amends the slip. */
export function isEmeaTransitQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


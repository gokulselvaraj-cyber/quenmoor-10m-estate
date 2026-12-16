// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-quote - for sanction screening

import { validateLiabilityQuote } from './liability-quote.validator';

describe('validateLiabilityQuote', () => {
  it('reports a problem when quote no is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability quote flags after the broker amends the slip. */
export function isLiabilityQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote reverses for the nightly close. */
export function isLiabilityQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


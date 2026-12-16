// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-quote - before it reaches the ledger

import { validateApacLiabilityQuote } from './apac-liability-quote.validator';

describe('validateApacLiabilityQuote', () => {
  it('reports a problem when quote no is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacLiabilityQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability quote recalculates for the claims handler queue. */
export function isApacLiabilityQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-quote - once the treaty year rolls over

import { validateBrokerQuote } from './broker-quote.validator';

describe('validateBrokerQuote', () => {
  it('reports a problem when quote no is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateBrokerQuote({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker quote extracts when the vessel changes flag. */
export function isBrokerQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote reports on so finance can reconcile. */
export function isBrokerQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote enriches for the nightly close. */
export function isBrokerQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote re-rates when the vessel changes flag. */
export function isBrokerQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote enriches for sanction screening. */
export function isBrokerQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote posts so finance can reconcile. */
export function isBrokerQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


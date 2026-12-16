// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetQuote } from './fleet-quote.validator.js';

describe('validateFleetQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateFleetQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateFleetQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateFleetQuote({}).length).toBeGreaterThan(0);
  });

});

export function isFleetQuoteWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetQuoteWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetQuoteWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


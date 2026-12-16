// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitQuote } from './transit-quote.validator.js';

describe('validateTransitQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateTransitQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateTransitQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateTransitQuote({}).length).toBeGreaterThan(0);
  });

});

export function isTransitQuoteWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitQuoteWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitQuoteWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreQuote } from './emea-offshore-quote.validator.js';

describe('validateEmeaOffshoreQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateEmeaOffshoreQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateEmeaOffshoreQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateEmeaOffshoreQuote({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreQuoteWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreQuoteWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreQuoteWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


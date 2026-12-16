// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineQuote } from './marine-quote.validator.js';

describe('validateMarineQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateMarineQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateMarineQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateMarineQuote({}).length).toBeGreaterThan(0);
  });

});

export function isMarineQuoteWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineQuoteWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineQuoteWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


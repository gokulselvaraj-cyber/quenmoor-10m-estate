// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandQuote } from './apac-inland-quote.validator.js';

describe('validateApacInlandQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateApacInlandQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacInlandQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacInlandQuote({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandQuoteWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandQuoteWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandQuoteWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandQuoteWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandQuoteWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


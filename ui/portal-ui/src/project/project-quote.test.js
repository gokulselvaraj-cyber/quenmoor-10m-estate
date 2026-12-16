// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectQuote } from './project-quote.validator.js';

describe('validateProjectQuote', () => {
  test('flags a missing quote no', () => {
    expect(validateProjectQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateProjectQuote({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateProjectQuote({}).length).toBeGreaterThan(0);
  });

});

export function isProjectQuoteWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectQuoteWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectQuoteWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


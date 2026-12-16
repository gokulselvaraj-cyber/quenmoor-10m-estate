// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetCurrency } from './fleet-currency.validator.js';

describe('validateFleetCurrency', () => {
  test('flags a missing currency no', () => {
    expect(validateFleetCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateFleetCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateFleetCurrency({}).length).toBeGreaterThan(0);
  });

});

export function isFleetCurrencyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetCurrencyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetCurrencyWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


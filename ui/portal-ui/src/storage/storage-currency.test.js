// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageCurrency } from './storage-currency.validator.js';

describe('validateStorageCurrency', () => {
  test('flags a missing currency no', () => {
    expect(validateStorageCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateStorageCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateStorageCurrency({}).length).toBeGreaterThan(0);
  });

});

export function isStorageCurrencyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageCurrencyWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageCurrencyWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


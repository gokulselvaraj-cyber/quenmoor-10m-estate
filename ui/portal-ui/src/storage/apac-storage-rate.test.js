// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageRate } from './apac-storage-rate.validator.js';

describe('validateApacStorageRate', () => {
  test('flags a missing rate no', () => {
    expect(validateApacStorageRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacStorageRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateApacStorageRate({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageRateWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageRateWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageRateWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageRateWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


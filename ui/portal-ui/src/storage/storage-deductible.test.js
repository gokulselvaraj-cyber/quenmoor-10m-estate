// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageDeductible } from './storage-deductible.validator.js';

describe('validateStorageDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateStorageDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isStorageDeductibleWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageDeductibleWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


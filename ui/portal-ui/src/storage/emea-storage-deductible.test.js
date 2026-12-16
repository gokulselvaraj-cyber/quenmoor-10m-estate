// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaStorageDeductible } from './emea-storage-deductible.validator.js';

describe('validateEmeaStorageDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateEmeaStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateEmeaStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateEmeaStorageDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateEmeaStorageDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaStorageDeductibleWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageDeductibleWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageDeductibleWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageDeductibleWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageDeductibleWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageDeductibleWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


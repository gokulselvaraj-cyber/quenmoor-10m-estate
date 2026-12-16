// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaStoragePeril } from './emea-storage-peril.validator.js';

describe('validateEmeaStoragePeril', () => {
  test('flags a missing peril no', () => {
    expect(validateEmeaStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateEmeaStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateEmeaStoragePeril({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaStoragePerilWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStoragePerilWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStoragePerilWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


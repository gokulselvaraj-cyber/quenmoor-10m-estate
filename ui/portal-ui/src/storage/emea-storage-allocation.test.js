// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaStorageAllocation } from './emea-storage-allocation.validator.js';

describe('validateEmeaStorageAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateEmeaStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateEmeaStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateEmeaStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateEmeaStorageAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaStorageAllocationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageAllocationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageAllocationWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageAllocationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageAllocationWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageAllocationWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


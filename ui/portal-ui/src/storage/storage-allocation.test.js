// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageAllocation } from './storage-allocation.validator.js';

describe('validateStorageAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateStorageAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateStorageAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isStorageAllocationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageAllocationWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


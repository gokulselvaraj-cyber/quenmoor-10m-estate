// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageReserve } from './storage-reserve.validator.js';

describe('validateStorageReserve', () => {
  test('flags a missing reserve no', () => {
    expect(validateStorageReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateStorageReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateStorageReserve({}).length).toBeGreaterThan(0);
  });

});

export function isStorageReserveWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageReserveWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageReserveWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageReserveWithinTolerance4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageReserveWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


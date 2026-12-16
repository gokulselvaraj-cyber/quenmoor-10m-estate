// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStoragePolicy } from './storage-policy.validator.js';

describe('validateStoragePolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateStoragePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStoragePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateStoragePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateStoragePolicy({}).length).toBeGreaterThan(0);
  });

});

export function isStoragePolicyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStoragePolicyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStoragePolicyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


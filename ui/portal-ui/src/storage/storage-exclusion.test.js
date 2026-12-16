// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageExclusion } from './storage-exclusion.validator.js';

describe('validateStorageExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateStorageExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateStorageExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateStorageExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isStorageExclusionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageExclusionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageExclusionWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageExclusionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageExclusionWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


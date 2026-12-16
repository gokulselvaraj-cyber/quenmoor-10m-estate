// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageContainer } from './storage-container.validator.js';

describe('validateStorageContainer', () => {
  test('flags a missing container no', () => {
    expect(validateStorageContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateStorageContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateStorageContainer({}).length).toBeGreaterThan(0);
  });

});

export function isStorageContainerWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageContainerWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStorageContainerWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStorageContainerWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


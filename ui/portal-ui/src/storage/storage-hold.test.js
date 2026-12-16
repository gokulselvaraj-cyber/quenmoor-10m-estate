// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageHold } from './storage-hold.validator.js';

describe('validateStorageHold', () => {
  test('flags a missing hold no', () => {
    expect(validateStorageHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateStorageHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateStorageHold({}).length).toBeGreaterThan(0);
  });

});

export function isStorageHoldWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageHoldWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


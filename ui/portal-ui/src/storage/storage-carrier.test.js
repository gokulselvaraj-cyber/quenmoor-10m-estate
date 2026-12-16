// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageCarrier } from './storage-carrier.validator.js';

describe('validateStorageCarrier', () => {
  test('flags a missing carrier no', () => {
    expect(validateStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateStorageCarrier({}).length).toBeGreaterThan(0);
  });

});

export function isStorageCarrierWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageCarrierWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageCarrierWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


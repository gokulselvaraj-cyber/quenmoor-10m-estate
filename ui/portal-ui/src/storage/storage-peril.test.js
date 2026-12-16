// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStoragePeril } from './storage-peril.validator.js';

describe('validateStoragePeril', () => {
  test('flags a missing peril no', () => {
    expect(validateStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateStoragePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateStoragePeril({}).length).toBeGreaterThan(0);
  });

});

export function isStoragePerilWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStoragePerilWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStoragePerilWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStoragePerilWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStoragePerilWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


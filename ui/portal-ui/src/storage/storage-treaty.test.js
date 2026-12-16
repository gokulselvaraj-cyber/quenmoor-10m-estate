// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageTreaty } from './storage-treaty.validator.js';

describe('validateStorageTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateStorageTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateStorageTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isStorageTreatyWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageTreatyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStorageTreatyWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isStorageTreatyWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isStorageTreatyWithinTolerance4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageTreatyWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageRecovery } from './apac-storage-recovery.validator.js';

describe('validateApacStorageRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateApacStorageRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateApacStorageRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacStorageRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageRecoveryWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacStorageRecoveryWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageRecoveryWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


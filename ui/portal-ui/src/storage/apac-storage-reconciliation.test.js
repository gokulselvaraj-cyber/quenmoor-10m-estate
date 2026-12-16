// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageReconciliation } from './apac-storage-reconciliation.validator.js';

describe('validateApacStorageReconciliation', () => {
  test('flags a missing reconciliation no', () => {
    expect(validateApacStorageReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateApacStorageReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacStorageReconciliation({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageReconciliationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageReconciliationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageReconciliationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


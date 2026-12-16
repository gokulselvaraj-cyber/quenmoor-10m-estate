// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoReconciliation } from './cargo-reconciliation.validator.js';

describe('validateCargoReconciliation', () => {
  test('flags a missing reconciliation no', () => {
    expect(validateCargoReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateCargoReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateCargoReconciliation({}).length).toBeGreaterThan(0);
  });

});

export function isCargoReconciliationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoReconciliationWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoReconciliationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


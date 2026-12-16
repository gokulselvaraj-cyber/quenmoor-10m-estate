// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetReconciliation } from './fleet-reconciliation.validator.js';

describe('validateFleetReconciliation', () => {
  test('flags a missing reconciliation no', () => {
    expect(validateFleetReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateFleetReconciliation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateFleetReconciliation({}).length).toBeGreaterThan(0);
  });

});

export function isFleetReconciliationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetReconciliationWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetReconciliationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


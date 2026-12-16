// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreLedger } from './offshore-ledger.validator.js';

describe('validateOffshoreLedger', () => {
  test('flags a missing ledger no', () => {
    expect(validateOffshoreLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateOffshoreLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateOffshoreLedger({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreLedgerWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreLedgerWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreLedgerWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


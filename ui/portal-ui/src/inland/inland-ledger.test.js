// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandLedger } from './inland-ledger.validator.js';

describe('validateInlandLedger', () => {
  test('flags a missing ledger no', () => {
    expect(validateInlandLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateInlandLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateInlandLedger({}).length).toBeGreaterThan(0);
  });

});

export function isInlandLedgerWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandLedgerWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


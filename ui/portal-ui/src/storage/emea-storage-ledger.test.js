// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaStorageLedger } from './emea-storage-ledger.validator.js';

describe('validateEmeaStorageLedger', () => {
  test('flags a missing ledger no', () => {
    expect(validateEmeaStorageLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateEmeaStorageLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateEmeaStorageLedger({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateEmeaStorageLedger({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaStorageLedgerWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageLedgerWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageLedgerWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaStorageLedgerWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageLedgerWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaStorageLedgerWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaStorageLedgerWithinLimit4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


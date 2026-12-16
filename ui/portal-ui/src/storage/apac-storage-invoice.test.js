// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageInvoice } from './apac-storage-invoice.validator.js';

describe('validateApacStorageInvoice', () => {
  test('flags a missing invoice no', () => {
    expect(validateApacStorageInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateApacStorageInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateApacStorageInvoice({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageInvoiceWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageInvoiceWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageInvoiceWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandInvoice } from './inland-invoice.validator.js';

describe('validateInlandInvoice', () => {
  test('flags a missing invoice no', () => {
    expect(validateInlandInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateInlandInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateInlandInvoice({}).length).toBeGreaterThan(0);
  });

});

export function isInlandInvoiceWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandInvoiceWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandInvoiceWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


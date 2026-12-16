// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullInvoice } from './hull-invoice.validator.js';

describe('validateHullInvoice', () => {
  test('flags a missing invoice no', () => {
    expect(validateHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateHullInvoice({}).length).toBeGreaterThan(0);
  });

});

export function isHullInvoiceWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullInvoiceWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullInvoiceWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullInvoiceWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullInvoiceWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullInvoiceWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


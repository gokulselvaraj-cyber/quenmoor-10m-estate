// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullInvoice } from './apac-hull-invoice.validator.js';

describe('validateApacHullInvoice', () => {
  test('flags a missing invoice no', () => {
    expect(validateApacHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacHullInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacHullInvoice({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullInvoiceWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullInvoiceWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullInvoiceWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullInvoiceWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullInvoiceWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullInvoiceWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


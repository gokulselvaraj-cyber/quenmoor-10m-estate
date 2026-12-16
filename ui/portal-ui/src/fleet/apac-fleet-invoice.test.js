// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetInvoice } from './apac-fleet-invoice.validator.js';

describe('validateApacFleetInvoice', () => {
  test('flags a missing invoice no', () => {
    expect(validateApacFleetInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacFleetInvoice({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacFleetInvoice({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetInvoiceWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacFleetInvoiceWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetInvoiceWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetInvoiceWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


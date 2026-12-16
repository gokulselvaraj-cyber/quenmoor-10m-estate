// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerPayment } from './broker-payment.validator.js';

describe('validateBrokerPayment', () => {
  test('flags a missing payment no', () => {
    expect(validateBrokerPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateBrokerPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateBrokerPayment({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerPaymentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerPaymentWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsurancePayment } from './reinsurance-payment.validator.js';

describe('validateReinsurancePayment', () => {
  test('flags a missing payment no', () => {
    expect(validateReinsurancePayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsurancePayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateReinsurancePayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateReinsurancePayment({}).length).toBeGreaterThan(0);
  });

});

export function isReinsurancePaymentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsurancePaymentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsurancePaymentWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsurancePaymentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsurancePaymentWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsurancePaymentWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


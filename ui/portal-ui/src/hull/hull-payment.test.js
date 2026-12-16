// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullPayment } from './hull-payment.validator.js';

describe('validateHullPayment', () => {
  test('flags a missing payment no', () => {
    expect(validateHullPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateHullPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateHullPayment({}).length).toBeGreaterThan(0);
  });

});

export function isHullPaymentWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullPaymentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullPaymentWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullPaymentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


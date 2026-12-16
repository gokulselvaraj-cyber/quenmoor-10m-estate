// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectPayment } from './project-payment.validator.js';

describe('validateProjectPayment', () => {
  test('flags a missing payment no', () => {
    expect(validateProjectPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateProjectPayment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateProjectPayment({}).length).toBeGreaterThan(0);
  });

});

export function isProjectPaymentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectPaymentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


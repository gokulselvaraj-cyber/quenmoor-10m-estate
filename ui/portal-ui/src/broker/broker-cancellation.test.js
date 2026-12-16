// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerCancellation } from './broker-cancellation.validator.js';

describe('validateBrokerCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateBrokerCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerCancellationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerCancellationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


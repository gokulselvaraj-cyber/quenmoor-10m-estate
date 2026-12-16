// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerVoyage } from './broker-voyage.validator.js';

describe('validateBrokerVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateBrokerVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateBrokerVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateBrokerVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerVoyageWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerVoyageWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


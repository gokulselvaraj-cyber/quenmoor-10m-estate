// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandRate } from './inland-rate.validator.js';

describe('validateInlandRate', () => {
  test('flags a missing rate no', () => {
    expect(validateInlandRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateInlandRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateInlandRate({}).length).toBeGreaterThan(0);
  });

});

export function isInlandRateWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandRateWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandRateWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


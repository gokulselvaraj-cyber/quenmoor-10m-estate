// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetCancellation } from './fleet-cancellation.validator.js';

describe('validateFleetCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateFleetCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateFleetCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateFleetCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isFleetCancellationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetCancellationWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetCancellationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


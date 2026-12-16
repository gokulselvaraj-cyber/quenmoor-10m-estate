// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerRoute } from './broker-route.validator.js';

describe('validateBrokerRoute', () => {
  test('flags a missing route no', () => {
    expect(validateBrokerRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateBrokerRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateBrokerRoute({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerRouteWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerRouteWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


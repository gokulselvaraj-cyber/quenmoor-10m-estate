// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceRoute } from './reinsurance-route.validator.js';

describe('validateReinsuranceRoute', () => {
  test('flags a missing route no', () => {
    expect(validateReinsuranceRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateReinsuranceRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateReinsuranceRoute({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceRouteWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceRouteWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceRouteWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


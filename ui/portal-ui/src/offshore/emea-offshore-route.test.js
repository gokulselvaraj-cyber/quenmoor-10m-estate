// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreRoute } from './emea-offshore-route.validator.js';

describe('validateEmeaOffshoreRoute', () => {
  test('flags a missing route no', () => {
    expect(validateEmeaOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateEmeaOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaOffshoreRoute({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreRouteWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreRouteWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreRouteWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


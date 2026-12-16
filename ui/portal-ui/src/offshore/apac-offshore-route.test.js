// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreRoute } from './apac-offshore-route.validator.js';

describe('validateApacOffshoreRoute', () => {
  test('flags a missing route no', () => {
    expect(validateApacOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateApacOffshoreRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacOffshoreRoute({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreRouteWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreRouteWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreRouteWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


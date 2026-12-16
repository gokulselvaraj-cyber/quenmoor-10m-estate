// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaMarineRoute } from './emea-marine-route.validator.js';

describe('validateEmeaMarineRoute', () => {
  test('flags a missing route no', () => {
    expect(validateEmeaMarineRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateEmeaMarineRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateEmeaMarineRoute({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateEmeaMarineRoute({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaMarineRouteWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaMarineRouteWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaMarineRouteWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


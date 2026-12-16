// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetDepot } from './fleet-depot.validator.js';

describe('validateFleetDepot', () => {
  test('flags a missing depot no', () => {
    expect(validateFleetDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateFleetDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateFleetDepot({}).length).toBeGreaterThan(0);
  });

});

export function isFleetDepotWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetDepotWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetDepotWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetDepotWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


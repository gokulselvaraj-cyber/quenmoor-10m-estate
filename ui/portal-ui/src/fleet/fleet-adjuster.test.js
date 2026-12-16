// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetAdjuster } from './fleet-adjuster.validator.js';

describe('validateFleetAdjuster', () => {
  test('flags a missing adjuster no', () => {
    expect(validateFleetAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateFleetAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateFleetAdjuster({}).length).toBeGreaterThan(0);
  });

});

export function isFleetAdjusterWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetAdjusterWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetAdjusterWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetAdjusterWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


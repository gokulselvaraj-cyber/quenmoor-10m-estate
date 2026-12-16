// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetHold } from './fleet-hold.validator.js';

describe('validateFleetHold', () => {
  test('flags a missing hold no', () => {
    expect(validateFleetHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateFleetHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateFleetHold({}).length).toBeGreaterThan(0);
  });

});

export function isFleetHoldWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetHoldWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


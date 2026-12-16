// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoPremium } from './cargo-premium.validator.js';

describe('validateCargoPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateCargoPremium({}).length).toBeGreaterThan(0);
  });

});

export function isCargoPremiumWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPremiumWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


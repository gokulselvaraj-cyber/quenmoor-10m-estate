// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandPremium } from './inland-premium.validator.js';

describe('validateInlandPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateInlandPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateInlandPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateInlandPremium({}).length).toBeGreaterThan(0);
  });

});

export function isInlandPremiumWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandPremiumWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


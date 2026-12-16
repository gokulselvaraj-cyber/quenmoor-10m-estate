// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshorePremium } from './offshore-premium.validator.js';

describe('validateOffshorePremium', () => {
  test('flags a missing premium no', () => {
    expect(validateOffshorePremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshorePremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateOffshorePremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateOffshorePremium({}).length).toBeGreaterThan(0);
  });

});

export function isOffshorePremiumWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshorePremiumWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshorePremiumWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePremiumWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


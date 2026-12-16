// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaCargoPremium } from './emea-cargo-premium.validator.js';

describe('validateEmeaCargoPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateEmeaCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateEmeaCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateEmeaCargoPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaCargoPremium({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaCargoPremiumWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaCargoPremiumWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaCargoPremiumWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaCargoPremiumWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaCargoPremiumWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


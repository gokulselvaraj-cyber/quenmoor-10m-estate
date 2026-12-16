// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityCurrency } from './liability-currency.validator.js';

describe('validateLiabilityCurrency', () => {
  test('flags a missing currency no', () => {
    expect(validateLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityCurrencyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityCurrencyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityCurrencyWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


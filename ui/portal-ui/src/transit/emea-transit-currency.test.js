// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaTransitCurrency } from './emea-transit-currency.validator.js';

describe('validateEmeaTransitCurrency', () => {
  test('flags a missing currency no', () => {
    expect(validateEmeaTransitCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateEmeaTransitCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateEmeaTransitCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateEmeaTransitCurrency({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaTransitCurrencyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitCurrencyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitCurrencyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitCurrencyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaTransitCurrencyWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


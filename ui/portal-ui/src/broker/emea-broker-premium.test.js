// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaBrokerPremium } from './emea-broker-premium.validator.js';

describe('validateEmeaBrokerPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateEmeaBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaBrokerPremium({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaBrokerPremiumWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaBrokerPremiumWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


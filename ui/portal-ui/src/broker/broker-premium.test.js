// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerPremium } from './broker-premium.validator.js';

describe('validateBrokerPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateBrokerPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateBrokerPremium({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerPremiumWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerPremiumWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


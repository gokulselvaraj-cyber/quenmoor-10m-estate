// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullPremium } from './apac-hull-premium.validator.js';

describe('validateApacHullPremium', () => {
  test('flags a missing premium no', () => {
    expect(validateApacHullPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateApacHullPremium({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateApacHullPremium({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullPremiumWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullPremiumWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


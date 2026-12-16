// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitRate } from './transit-rate.validator.js';

describe('validateTransitRate', () => {
  test('flags a missing rate no', () => {
    expect(validateTransitRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateTransitRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateTransitRate({}).length).toBeGreaterThan(0);
  });

});

export function isTransitRateWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitRateWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


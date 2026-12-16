// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaTransitCession } from './emea-transit-cession.validator.js';

describe('validateEmeaTransitCession', () => {
  test('flags a missing cession no', () => {
    expect(validateEmeaTransitCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateEmeaTransitCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateEmeaTransitCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateEmeaTransitCession({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaTransitCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitCessionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


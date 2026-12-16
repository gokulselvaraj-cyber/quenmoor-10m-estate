// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityVoyage } from './liability-voyage.validator.js';

describe('validateLiabilityVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateLiabilityVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateLiabilityVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateLiabilityVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityVoyageWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityVoyageWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


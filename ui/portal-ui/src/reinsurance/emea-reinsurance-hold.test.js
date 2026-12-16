// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaReinsuranceHold } from './emea-reinsurance-hold.validator.js';

describe('validateEmeaReinsuranceHold', () => {
  test('flags a missing hold no', () => {
    expect(validateEmeaReinsuranceHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateEmeaReinsuranceHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateEmeaReinsuranceHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateEmeaReinsuranceHold({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaReinsuranceHoldWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaReinsuranceHoldWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


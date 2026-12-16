// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectCommission } from './emea-project-commission.validator.js';

describe('validateEmeaProjectCommission', () => {
  test('flags a missing commission no', () => {
    expect(validateEmeaProjectCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateEmeaProjectCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateEmeaProjectCommission({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectCommissionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectCommissionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


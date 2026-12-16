// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceCommission } from './reinsurance-commission.validator.js';

describe('validateReinsuranceCommission', () => {
  test('flags a missing commission no', () => {
    expect(validateReinsuranceCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateReinsuranceCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateReinsuranceCommission({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceCommissionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceCommissionWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


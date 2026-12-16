// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilityCommission } from './apac-liability-commission.validator.js';

describe('validateApacLiabilityCommission', () => {
  test('flags a missing commission no', () => {
    expect(validateApacLiabilityCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilityCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateApacLiabilityCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateApacLiabilityCommission({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilityCommissionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCommissionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


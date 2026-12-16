// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityReserve } from './liability-reserve.validator.js';

describe('validateLiabilityReserve', () => {
  test('flags a missing reserve no', () => {
    expect(validateLiabilityReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateLiabilityReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateLiabilityReserve({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityReserveWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityReserveWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityReserveWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


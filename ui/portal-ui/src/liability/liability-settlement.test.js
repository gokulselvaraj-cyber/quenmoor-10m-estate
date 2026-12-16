// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilitySettlement } from './liability-settlement.validator.js';

describe('validateLiabilitySettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateLiabilitySettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilitySettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateLiabilitySettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateLiabilitySettlement({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilitySettlementWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilitySettlementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilitySettlementWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilitySettlementWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


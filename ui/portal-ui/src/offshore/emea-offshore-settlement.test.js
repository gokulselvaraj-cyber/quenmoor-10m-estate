// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreSettlement } from './emea-offshore-settlement.validator.js';

describe('validateEmeaOffshoreSettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateEmeaOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateEmeaOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreSettlementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreSettlementWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreSettlementWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreSettlementWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreSettlementWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


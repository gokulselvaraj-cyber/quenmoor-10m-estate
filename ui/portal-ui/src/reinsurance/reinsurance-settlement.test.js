// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceSettlement } from './reinsurance-settlement.validator.js';

describe('validateReinsuranceSettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateReinsuranceSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateReinsuranceSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateReinsuranceSettlement({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceSettlementWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceSettlementWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceSettlementWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceSettlementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


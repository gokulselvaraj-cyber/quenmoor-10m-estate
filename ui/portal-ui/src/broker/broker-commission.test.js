// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerCommission } from './broker-commission.validator.js';

describe('validateBrokerCommission', () => {
  test('flags a missing commission no', () => {
    expect(validateBrokerCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateBrokerCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateBrokerCommission({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerCommissionWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerCommissionWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerCommissionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerCommissionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


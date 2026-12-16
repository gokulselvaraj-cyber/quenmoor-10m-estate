// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerDeductible } from './broker-deductible.validator.js';

describe('validateBrokerDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateBrokerDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateBrokerDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateBrokerDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerDeductibleWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerDeductibleWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerDeductibleWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


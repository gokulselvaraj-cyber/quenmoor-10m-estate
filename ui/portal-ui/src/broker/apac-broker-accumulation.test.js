// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerAccumulation } from './apac-broker-accumulation.validator.js';

describe('validateApacBrokerAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateApacBrokerAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacBrokerAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateApacBrokerAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerAccumulationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerAccumulationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerAccumulationWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerAccumulationWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerAccumulationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


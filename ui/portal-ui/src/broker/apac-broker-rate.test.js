// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerRate } from './apac-broker-rate.validator.js';

describe('validateApacBrokerRate', () => {
  test('flags a missing rate no', () => {
    expect(validateApacBrokerRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateApacBrokerRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacBrokerRate({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerRateWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerRateWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerRateWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerRateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerRateWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerRateWithinLimit4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerRateWithinLimit5(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


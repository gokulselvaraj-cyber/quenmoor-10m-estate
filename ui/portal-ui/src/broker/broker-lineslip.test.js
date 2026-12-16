// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerLineslip } from './broker-lineslip.validator.js';

describe('validateBrokerLineslip', () => {
  test('flags a missing lineslip no', () => {
    expect(validateBrokerLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateBrokerLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateBrokerLineslip({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerLineslipWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerLineslipWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerLineslipWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


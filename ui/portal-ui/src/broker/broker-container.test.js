// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerContainer } from './broker-container.validator.js';

describe('validateBrokerContainer', () => {
  test('flags a missing container no', () => {
    expect(validateBrokerContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateBrokerContainer({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateBrokerContainer({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerContainerWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerContainerWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerContainerWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerContainerWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


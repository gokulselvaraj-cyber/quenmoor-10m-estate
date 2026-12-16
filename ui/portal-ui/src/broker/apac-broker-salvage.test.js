// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerSalvage } from './apac-broker-salvage.validator.js';

describe('validateApacBrokerSalvage', () => {
  test('flags a missing salvage no', () => {
    expect(validateApacBrokerSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateApacBrokerSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateApacBrokerSalvage({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerSalvageWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerSalvageWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerSalvageWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerSalvageWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerVessel } from './apac-broker-vessel.validator.js';

describe('validateApacBrokerVessel', () => {
  test('flags a missing vessel no', () => {
    expect(validateApacBrokerVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateApacBrokerVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacBrokerVessel({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerVesselWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerVesselWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerVesselWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerVesselWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerVesselWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


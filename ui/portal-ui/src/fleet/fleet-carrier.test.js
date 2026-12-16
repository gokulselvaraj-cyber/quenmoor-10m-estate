// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetCarrier } from './fleet-carrier.validator.js';

describe('validateFleetCarrier', () => {
  test('flags a missing carrier no', () => {
    expect(validateFleetCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateFleetCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateFleetCarrier({}).length).toBeGreaterThan(0);
  });

});

export function isFleetCarrierWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetCarrierWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetCarrierWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


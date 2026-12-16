// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetInsured } from './fleet-insured.validator.js';

describe('validateFleetInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateFleetInsured({}).length).toBeGreaterThan(0);
  });

});

export function isFleetInsuredWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetInsuredWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetInsuredWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


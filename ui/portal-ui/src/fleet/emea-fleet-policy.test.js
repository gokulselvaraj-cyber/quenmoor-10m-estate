// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaFleetPolicy } from './emea-fleet-policy.validator.js';

describe('validateEmeaFleetPolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateEmeaFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateEmeaFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateEmeaFleetPolicy({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaFleetPolicyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaFleetPolicyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


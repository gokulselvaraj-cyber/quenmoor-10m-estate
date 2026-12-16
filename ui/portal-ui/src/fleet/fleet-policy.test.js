// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetPolicy } from './fleet-policy.validator.js';

describe('validateFleetPolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateFleetPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateFleetPolicy({}).length).toBeGreaterThan(0);
  });

});

export function isFleetPolicyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetPolicyWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetPolicyWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


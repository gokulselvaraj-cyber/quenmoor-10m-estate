// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineRenewal } from './apac-marine-renewal.validator.js';

describe('validateApacMarineRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateApacMarineRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateApacMarineRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateApacMarineRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineRenewalWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineRenewalWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineRenewalWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


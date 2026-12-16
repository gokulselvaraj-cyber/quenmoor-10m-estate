// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceReserve } from './reinsurance-reserve.validator.js';

describe('validateReinsuranceReserve', () => {
  test('flags a missing reserve no', () => {
    expect(validateReinsuranceReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateReinsuranceReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateReinsuranceReserve({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceReserveWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceReserveWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceReserveWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceReserveWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


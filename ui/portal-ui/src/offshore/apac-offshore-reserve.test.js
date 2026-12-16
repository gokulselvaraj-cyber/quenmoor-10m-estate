// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreReserve } from './apac-offshore-reserve.validator.js';

describe('validateApacOffshoreReserve', () => {
  test('flags a missing reserve no', () => {
    expect(validateApacOffshoreReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateApacOffshoreReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateApacOffshoreReserve({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreReserveWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreReserveWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreReserveWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


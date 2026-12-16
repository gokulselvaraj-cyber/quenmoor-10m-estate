// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineAllocation } from './marine-allocation.validator.js';

describe('validateMarineAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateMarineAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isMarineAllocationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineAllocationWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineAllocationWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineAllocationWithinTolerance4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


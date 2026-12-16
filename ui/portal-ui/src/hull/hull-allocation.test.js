// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullAllocation } from './hull-allocation.validator.js';

describe('validateHullAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateHullAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateHullAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateHullAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isHullAllocationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullAllocationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullAllocationWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullAllocationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


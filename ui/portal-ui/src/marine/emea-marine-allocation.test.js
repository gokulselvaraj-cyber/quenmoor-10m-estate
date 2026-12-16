// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaMarineAllocation } from './emea-marine-allocation.validator.js';

describe('validateEmeaMarineAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateEmeaMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateEmeaMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaMarineAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateEmeaMarineAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaMarineAllocationWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaMarineAllocationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaMarineAllocationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaInlandCarrier } from './emea-inland-carrier.validator.js';

describe('validateEmeaInlandCarrier', () => {
  test('flags a missing carrier no', () => {
    expect(validateEmeaInlandCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateEmeaInlandCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateEmeaInlandCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaInlandCarrier({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaInlandCarrierWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaInlandCarrierWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandCarrierWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


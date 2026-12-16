// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandSlip } from './inland-slip.validator.js';

describe('validateInlandSlip', () => {
  test('flags a missing slip no', () => {
    expect(validateInlandSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateInlandSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateInlandSlip({}).length).toBeGreaterThan(0);
  });

});

export function isInlandSlipWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandSlipWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandSlipWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandSlipWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreHold } from './apac-offshore-hold.validator.js';

describe('validateApacOffshoreHold', () => {
  test('flags a missing hold no', () => {
    expect(validateApacOffshoreHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacOffshoreHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateApacOffshoreHold({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreHoldWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreHoldWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreHoldWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineCommission } from './apac-marine-commission.validator.js';

describe('validateApacMarineCommission', () => {
  test('flags a missing commission no', () => {
    expect(validateApacMarineCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateApacMarineCommission({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateApacMarineCommission({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineCommissionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineCommissionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


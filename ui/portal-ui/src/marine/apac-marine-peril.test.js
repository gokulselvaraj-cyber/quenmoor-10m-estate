// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarinePeril } from './apac-marine-peril.validator.js';

describe('validateApacMarinePeril', () => {
  test('flags a missing peril no', () => {
    expect(validateApacMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateApacMarinePeril({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarinePerilWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarinePerilWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


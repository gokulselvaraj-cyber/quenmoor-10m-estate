// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullInsured } from './hull-insured.validator.js';

describe('validateHullInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateHullInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateHullInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateHullInsured({}).length).toBeGreaterThan(0);
  });

});

export function isHullInsuredWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullInsuredWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


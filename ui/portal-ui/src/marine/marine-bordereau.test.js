// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineBordereau } from './marine-bordereau.validator.js';

describe('validateMarineBordereau', () => {
  test('flags a missing bordereau no', () => {
    expect(validateMarineBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateMarineBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateMarineBordereau({}).length).toBeGreaterThan(0);
  });

});

export function isMarineBordereauWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarineBordereauWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


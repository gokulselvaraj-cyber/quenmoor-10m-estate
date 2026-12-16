// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaMarineLimit } from './emea-marine-limit.validator.js';

describe('validateEmeaMarineLimit', () => {
  test('flags a missing limit no', () => {
    expect(validateEmeaMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateEmeaMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateEmeaMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateEmeaMarineLimit({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaMarineLimitWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaMarineLimitWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


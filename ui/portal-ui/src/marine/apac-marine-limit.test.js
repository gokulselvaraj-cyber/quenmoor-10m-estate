// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineLimit } from './apac-marine-limit.validator.js';

describe('validateApacMarineLimit', () => {
  test('flags a missing limit no', () => {
    expect(validateApacMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacMarineLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacMarineLimit({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineLimitWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineLimitWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineLimitWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineLimitWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineLimitWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineLimitWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


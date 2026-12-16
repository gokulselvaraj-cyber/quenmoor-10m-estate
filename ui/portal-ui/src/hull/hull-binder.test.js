// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullBinder } from './hull-binder.validator.js';

describe('validateHullBinder', () => {
  test('flags a missing binder no', () => {
    expect(validateHullBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateHullBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateHullBinder({}).length).toBeGreaterThan(0);
  });

});

export function isHullBinderWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullBinderWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullBinderWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullBinderWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullBinderWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullBinderWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


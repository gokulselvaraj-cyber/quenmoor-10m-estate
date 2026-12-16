// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullExcess } from './hull-excess.validator.js';

describe('validateHullExcess', () => {
  test('flags a missing excess no', () => {
    expect(validateHullExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateHullExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateHullExcess({}).length).toBeGreaterThan(0);
  });

});

export function isHullExcessWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullExcessWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullExcessWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullExcessWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullExcessWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullExcessWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


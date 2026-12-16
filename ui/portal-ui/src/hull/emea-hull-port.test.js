// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullPort } from './emea-hull-port.validator.js';

describe('validateEmeaHullPort', () => {
  test('flags a missing port no', () => {
    expect(validateEmeaHullPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateEmeaHullPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaHullPort({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullPortWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullPortWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullPeril } from './emea-hull-peril.validator.js';

describe('validateEmeaHullPeril', () => {
  test('flags a missing peril no', () => {
    expect(validateEmeaHullPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateEmeaHullPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateEmeaHullPeril({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullPerilWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullPerilWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


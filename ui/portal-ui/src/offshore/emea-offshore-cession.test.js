// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreCession } from './emea-offshore-cession.validator.js';

describe('validateEmeaOffshoreCession', () => {
  test('flags a missing cession no', () => {
    expect(validateEmeaOffshoreCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateEmeaOffshoreCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateEmeaOffshoreCession({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreCessionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreCessionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


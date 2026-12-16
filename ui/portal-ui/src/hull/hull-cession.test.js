// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullCession } from './hull-cession.validator.js';

describe('validateHullCession', () => {
  test('flags a missing cession no', () => {
    expect(validateHullCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateHullCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateHullCession({}).length).toBeGreaterThan(0);
  });

});

export function isHullCessionWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullCessionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullCessionWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


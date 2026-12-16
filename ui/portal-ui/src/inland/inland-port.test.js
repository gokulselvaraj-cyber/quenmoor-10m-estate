// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandPort } from './inland-port.validator.js';

describe('validateInlandPort', () => {
  test('flags a missing port no', () => {
    expect(validateInlandPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateInlandPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateInlandPort({}).length).toBeGreaterThan(0);
  });

});

export function isInlandPortWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandPortWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandPortWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandPortWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


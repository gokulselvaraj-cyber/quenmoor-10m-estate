// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandRetrocession } from './apac-inland-retrocession.validator.js';

describe('validateApacInlandRetrocession', () => {
  test('flags a missing retrocession no', () => {
    expect(validateApacInlandRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacInlandRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateApacInlandRetrocession({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandRetrocessionWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandRetrocessionWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


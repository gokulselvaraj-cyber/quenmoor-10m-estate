// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceCondition } from './reinsurance-condition.validator.js';

describe('validateReinsuranceCondition', () => {
  test('flags a missing condition no', () => {
    expect(validateReinsuranceCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateReinsuranceCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateReinsuranceCondition({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceConditionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceConditionWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


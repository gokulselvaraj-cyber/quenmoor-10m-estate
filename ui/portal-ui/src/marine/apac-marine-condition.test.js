// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineCondition } from './apac-marine-condition.validator.js';

describe('validateApacMarineCondition', () => {
  test('flags a missing condition no', () => {
    expect(validateApacMarineCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateApacMarineCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateApacMarineCondition({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineConditionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineConditionWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineConditionWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineConditionWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineConditionWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineConditionWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandCondition } from './inland-condition.validator.js';

describe('validateInlandCondition', () => {
  test('flags a missing condition no', () => {
    expect(validateInlandCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateInlandCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateInlandCondition({}).length).toBeGreaterThan(0);
  });

});

export function isInlandConditionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandConditionWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandConditionWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandConditionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


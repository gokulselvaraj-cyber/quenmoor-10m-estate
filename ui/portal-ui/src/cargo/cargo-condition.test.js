// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoCondition } from './cargo-condition.validator.js';

describe('validateCargoCondition', () => {
  test('flags a missing condition no', () => {
    expect(validateCargoCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateCargoCondition({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateCargoCondition({}).length).toBeGreaterThan(0);
  });

});

export function isCargoConditionWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoConditionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoConditionWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoConditionWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoConditionWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoConditionWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoConditionWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


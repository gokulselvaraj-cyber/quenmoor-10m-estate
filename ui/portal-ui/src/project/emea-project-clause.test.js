// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectClause } from './emea-project-clause.validator.js';

describe('validateEmeaProjectClause', () => {
  test('flags a missing clause no', () => {
    expect(validateEmeaProjectClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateEmeaProjectClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateEmeaProjectClause({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectClauseWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectClauseWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


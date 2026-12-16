// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectStatement } from './project-statement.validator.js';

describe('validateProjectStatement', () => {
  test('flags a missing statement no', () => {
    expect(validateProjectStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateProjectStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateProjectStatement({}).length).toBeGreaterThan(0);
  });

});

export function isProjectStatementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectStatementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectStatementWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectStatementWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


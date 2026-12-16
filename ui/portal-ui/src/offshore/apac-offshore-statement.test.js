// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreStatement } from './apac-offshore-statement.validator.js';

describe('validateApacOffshoreStatement', () => {
  test('flags a missing statement no', () => {
    expect(validateApacOffshoreStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateApacOffshoreStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateApacOffshoreStatement({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreStatementWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreStatementWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreStatementWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreStatementWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


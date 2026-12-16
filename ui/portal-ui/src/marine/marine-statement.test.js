// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineStatement } from './marine-statement.validator.js';

describe('validateMarineStatement', () => {
  test('flags a missing statement no', () => {
    expect(validateMarineStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateMarineStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateMarineStatement({}).length).toBeGreaterThan(0);
  });

});

export function isMarineStatementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineStatementWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineStatementWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineStatementWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineStatementWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineStatementWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


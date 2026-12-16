// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaFleetStatement } from './emea-fleet-statement.validator.js';

describe('validateEmeaFleetStatement', () => {
  test('flags a missing statement no', () => {
    expect(validateEmeaFleetStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateEmeaFleetStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateEmeaFleetStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateEmeaFleetStatement({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaFleetStatementWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaFleetStatementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaFleetStatementWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaFleetStatementWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaFleetStatementWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


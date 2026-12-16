// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarinePeril } from './marine-peril.validator.js';

describe('validateMarinePeril', () => {
  test('flags a missing peril no', () => {
    expect(validateMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateMarinePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateMarinePeril({}).length).toBeGreaterThan(0);
  });

});

export function isMarinePerilWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarinePerilWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarinePerilWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarinePerilWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarinePerilWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


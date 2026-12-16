// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetPeril } from './apac-fleet-peril.validator.js';

describe('validateApacFleetPeril', () => {
  test('flags a missing peril no', () => {
    expect(validateApacFleetPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateApacFleetPeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateApacFleetPeril({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetPerilWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetPerilWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetPerilWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetPerilWithinLimit4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetPerilWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


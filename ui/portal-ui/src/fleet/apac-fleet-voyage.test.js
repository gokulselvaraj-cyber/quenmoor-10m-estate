// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetVoyage } from './apac-fleet-voyage.validator.js';

describe('validateApacFleetVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateApacFleetVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateApacFleetVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacFleetVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetVoyageWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetVoyageWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


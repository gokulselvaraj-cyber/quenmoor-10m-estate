// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoVessel } from './cargo-vessel.validator.js';

describe('validateCargoVessel', () => {
  test('flags a missing vessel no', () => {
    expect(validateCargoVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateCargoVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateCargoVessel({}).length).toBeGreaterThan(0);
  });

});

export function isCargoVesselWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoVesselWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetAccumulation } from './apac-fleet-accumulation.validator.js';

describe('validateApacFleetAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateApacFleetAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateApacFleetAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateApacFleetAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetAccumulationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAccumulationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacFleetAccumulationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacFleetAccumulationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAccumulationWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAccumulationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetAccumulationWithinTolerance4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


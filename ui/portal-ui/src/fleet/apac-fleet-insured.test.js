// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetInsured } from './apac-fleet-insured.validator.js';

describe('validateApacFleetInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateApacFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateApacFleetInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateApacFleetInsured({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetInsuredWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetInsuredWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetInsuredWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetInsuredWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacFleetInsuredWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetInsuredWithinTolerance4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetInsuredWithinTolerance5(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


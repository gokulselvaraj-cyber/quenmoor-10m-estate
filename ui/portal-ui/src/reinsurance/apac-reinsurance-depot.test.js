// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceDepot } from './apac-reinsurance-depot.validator.js';

describe('validateApacReinsuranceDepot', () => {
  test('flags a missing depot no', () => {
    expect(validateApacReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateApacReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateApacReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceDepotWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDepotWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsuranceDepotWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDepotWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDepotWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


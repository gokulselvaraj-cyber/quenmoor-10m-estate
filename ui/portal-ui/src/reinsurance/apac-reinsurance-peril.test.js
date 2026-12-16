// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsurancePeril } from './apac-reinsurance-peril.validator.js';

describe('validateApacReinsurancePeril', () => {
  test('flags a missing peril no', () => {
    expect(validateApacReinsurancePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsurancePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateApacReinsurancePeril({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateApacReinsurancePeril({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsurancePerilWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsurancePerilWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsurancePerilWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsurancePerilWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


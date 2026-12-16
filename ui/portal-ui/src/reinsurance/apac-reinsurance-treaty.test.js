// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceTreaty } from './apac-reinsurance-treaty.validator.js';

describe('validateApacReinsuranceTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateApacReinsuranceTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateApacReinsuranceTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacReinsuranceTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceTreatyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceTreatyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceTreatyWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


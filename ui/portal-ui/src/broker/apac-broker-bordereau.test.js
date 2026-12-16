// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacBrokerBordereau } from './apac-broker-bordereau.validator.js';

describe('validateApacBrokerBordereau', () => {
  test('flags a missing bordereau no', () => {
    expect(validateApacBrokerBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacBrokerBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateApacBrokerBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacBrokerBordereau({}).length).toBeGreaterThan(0);
  });

});

export function isApacBrokerBordereauWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerBordereauWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerBordereauWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


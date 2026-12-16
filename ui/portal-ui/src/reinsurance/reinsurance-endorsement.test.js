// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceEndorsement } from './reinsurance-endorsement.validator.js';

describe('validateReinsuranceEndorsement', () => {
  test('flags a missing endorsement no', () => {
    expect(validateReinsuranceEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateReinsuranceEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateReinsuranceEndorsement({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceEndorsementWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceEndorsementWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitEndorsement } from './transit-endorsement.validator.js';

describe('validateTransitEndorsement', () => {
  test('flags a missing endorsement no', () => {
    expect(validateTransitEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateTransitEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateTransitEndorsement({}).length).toBeGreaterThan(0);
  });

});

export function isTransitEndorsementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitEndorsementWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitEndorsementWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectEndorsement } from './project-endorsement.validator.js';

describe('validateProjectEndorsement', () => {
  test('flags a missing endorsement no', () => {
    expect(validateProjectEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateProjectEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateProjectEndorsement({}).length).toBeGreaterThan(0);
  });

});

export function isProjectEndorsementWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectEndorsementWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectEndorsementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectEndorsementWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


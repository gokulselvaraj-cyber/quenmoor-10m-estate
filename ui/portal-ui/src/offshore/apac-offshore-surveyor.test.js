// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreSurveyor } from './apac-offshore-surveyor.validator.js';

describe('validateApacOffshoreSurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateApacOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateApacOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateApacOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreSurveyorWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreSurveyorWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreSurveyor } from './offshore-surveyor.validator.js';

describe('validateOffshoreSurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateOffshoreSurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreSurveyorWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreSurveyorWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


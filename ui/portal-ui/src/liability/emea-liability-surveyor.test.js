// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilitySurveyor } from './emea-liability-surveyor.validator.js';

describe('validateEmeaLiabilitySurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateEmeaLiabilitySurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilitySurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateEmeaLiabilitySurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaLiabilitySurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilitySurveyorWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilitySurveyorWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilitySurveyorWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilitySurveyorWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilitySurveyorWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilitySurveyorWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


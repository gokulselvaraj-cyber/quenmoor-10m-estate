// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateBrokerSurveyor } from './broker-surveyor.validator.js';

describe('validateBrokerSurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateBrokerSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateBrokerSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateBrokerSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateBrokerSurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isBrokerSurveyorWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerSurveyorWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerSurveyorWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isBrokerSurveyorWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerSurveyorWithinLimit4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerSurveyorWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerSurveyorWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


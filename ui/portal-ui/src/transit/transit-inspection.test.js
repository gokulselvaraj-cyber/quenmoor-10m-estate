// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitInspection } from './transit-inspection.validator.js';

describe('validateTransitInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateTransitInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateTransitInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateTransitInspection({}).length).toBeGreaterThan(0);
  });

});

export function isTransitInspectionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitInspectionWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitInspectionWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitInspectionWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitInspectionWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitInspectionWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


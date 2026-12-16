// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullInspection } from './apac-hull-inspection.validator.js';

describe('validateApacHullInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateApacHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateApacHullInspection({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullInspectionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullInspectionWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullInspectionWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullInspectionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullInspectionWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


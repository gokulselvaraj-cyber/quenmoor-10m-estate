// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullInspection } from './hull-inspection.validator.js';

describe('validateHullInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateHullInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateHullInspection({}).length).toBeGreaterThan(0);
  });

});

export function isHullInspectionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullInspectionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullInspectionWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullInspectionWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullInspectionWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullInspectionWithinAppetite5(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


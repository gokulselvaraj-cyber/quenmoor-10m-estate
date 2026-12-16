// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshorePort } from './offshore-port.validator.js';

describe('validateOffshorePort', () => {
  test('flags a missing port no', () => {
    expect(validateOffshorePort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshorePort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateOffshorePort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateOffshorePort({}).length).toBeGreaterThan(0);
  });

});

export function isOffshorePortWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshorePortWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePortWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePortWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshorePortWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshorePortWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


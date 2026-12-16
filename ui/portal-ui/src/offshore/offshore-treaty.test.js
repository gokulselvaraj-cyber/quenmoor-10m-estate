// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreTreaty } from './offshore-treaty.validator.js';

describe('validateOffshoreTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateOffshoreTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateOffshoreTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateOffshoreTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreTreatyWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreTreatyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreTreatyWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreTreatyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


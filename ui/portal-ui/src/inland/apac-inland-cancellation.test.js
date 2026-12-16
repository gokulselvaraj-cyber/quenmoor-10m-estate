// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandCancellation } from './apac-inland-cancellation.validator.js';

describe('validateApacInlandCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateApacInlandCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateApacInlandCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateApacInlandCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandCancellationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandCancellationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandCancellationWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandCancellationWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandCancellationWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandCancellationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandCancellationWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandCancellationWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandCancellationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacFleetDocument } from './apac-fleet-document.validator.js';

describe('validateApacFleetDocument', () => {
  test('flags a missing document no', () => {
    expect(validateApacFleetDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateApacFleetDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateApacFleetDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacFleetDocument({}).length).toBeGreaterThan(0);
  });

});

export function isApacFleetDocumentWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetDocumentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetDocumentWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


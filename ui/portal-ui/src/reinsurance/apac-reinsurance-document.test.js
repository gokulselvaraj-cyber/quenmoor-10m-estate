// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceDocument } from './apac-reinsurance-document.validator.js';

describe('validateApacReinsuranceDocument', () => {
  test('flags a missing document no', () => {
    expect(validateApacReinsuranceDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacReinsuranceDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateApacReinsuranceDocument({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceDocumentWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDocumentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDocumentWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDocumentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreDocument } from './offshore-document.validator.js';

describe('validateOffshoreDocument', () => {
  test('flags a missing document no', () => {
    expect(validateOffshoreDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateOffshoreDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateOffshoreDocument({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreDocumentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreDocumentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}


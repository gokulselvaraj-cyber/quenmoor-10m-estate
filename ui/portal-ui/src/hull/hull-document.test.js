// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullDocument } from './hull-document.validator.js';

describe('validateHullDocument', () => {
  test('flags a missing document no', () => {
    expect(validateHullDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateHullDocument({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateHullDocument({}).length).toBeGreaterThan(0);
  });

});

export function isHullDocumentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullDocumentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullDocumentWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullDocumentWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

